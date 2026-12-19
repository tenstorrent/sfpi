#!/usr/bin/env bash

set -eo pipefail
BIN="$(dirname "$0")"

if ! [[ "$BIN" -ef "scripts" ]]; then
    echo "run this script from repo's top directory" >&2
    exit 1
fi

BUILD=
cross_arch=
ci=false
force=false
no_txz=false
tt_built=false
txz_only=false
while [ "$#" -ne 0 ] ; do
    case "$1" in
        --ci) ci=true ;;
        --cross-arch=*) cross_arch="${1#*=}" ;;
        --dir=*) BUILD="${1#*=}" ;;
        --force) force=true ;;
        --tt-built) tt_built=true ;;
        --txz-only) txz_only=true ;;
        --no-txz) no_txz=true ;;
        -*) echo "Unknown option '$1'" >&2 ; exit 2 ;;
        *) break ;;
    esac
    shift
done
BUILD=${BUILD:-build${cross_arch:+-$cross_arch}}

if [[ -r $BUILD/version ]]; then
    source $BUILD/version
else
    echo "No $BUILD/version file present" >&2
    exit 1
fi
echo "INFO: Version: $sfpi_version"

# A toolchain built for another arch (build.sh --cross-arch)
sfpi_cross_arch=
cross_host=
if [[ -r $BUILD/cross ]]; then
    source $BUILD/cross
    cross_host=$sfpi_cross_arch-linux-gnu
    echo "INFO: Cross: $sfpi_cross_arch"
fi

# Ask sfpi-info.sh about this build
sfpi_info () {
    cat $BUILD/version ${sfpi_cross_arch:+$BUILD/cross} | $BIN/sfpi-info.sh "$@"
}

if ! $ci ; then
    # extract git hashes for here and each submodule
    $BIN/git-hash.sh "$sfpi_version" >$BUILD/hashes.post
    if ! cmp -s $BUILD/hashes.pre $BUILD/hashes.post ; then
        echo "*** WARNING: Source tree has changed since build started ***" >&2
        if ! $force; then
            exit 1
        fi
    fi
fi

find $BUILD/sfpi/compiler -type f -executable -exec file {} \; | \
    sed -e '/ELF ..-bit /{s/:.*//;p}' -e d | xargs ${cross_host:+$cross_host-}strip -g

rm -rf $BUILD/release
mkdir $BUILD/release

eval $(sfpi_info HASH)
version_file=$BUILD/release/$sfpi_filename.version
cp $BUILD/version $version_file

if ! $no_txz; then
    tar cJf $BUILD/release/$sfpi_filename.txz -C $BUILD sfpi
    echo "INFO: Tarball: $BUILD/release/$sfpi_filename.txz"
    sfpi_info HASH $BUILD/release/$sfpi_filename.txz >>$version_file
fi

if ! $txz_only; then
    # Get the set of shared objects we use and figure what packages they come from.
    # tuples of debian:fedora names
    pkgs=
    # The shared objects needed by the programs named on stdin
    shared_objects () {
        if [[ -n $cross_host ]]; then
            # cannot ldd them, ask for their direct dependencies
            xargs -n 1 $cross_host-readelf -d \
                | sed -e '/(NEEDED)/{s/.*\[\(.*\)\]/\1/;p}' -e d
        else
            xargs ldd | sed -e '/ => /{s/^'"\t"'\([^ ]*\).*/\1/;p}' -e d
        fi
    }
    for so in $(find $BUILD/sfpi/compiler -type f -executable -exec file {} \; | \
                    sed -e '/ELF ..-bit /{s/:.*//;p}' -e d | shared_objects | sort -u)
    do
        case $so in
            ld-linux-*.so* | */ld-linux-*.so*) ;; # loader, bare when readelf names it
            linux-vdso.so*) ;;  # kernel vdso
            libc.so*) pkgs+='libc6:glibc' ;; # c library
            libexpat.so*) pkgs+=" libexpat1:expat";;
            libgcc_s.so*) ;; # compiler support
            libgmp.so*) pkgs+=" libgmp10:gmp";;
            libisl.so*) pkgs+=" libisl23:isl";;
            liblzma.so*) pkgs+=" liblzma5:xz-libs";;
            libm.so*) ;; # c library
            libmpc.so*) pkgs+=" libmpc3:libmpc";;
            libmpfr.so*) pkgs+=" libmpfr6:mpfr";;
            libncursesw.so*) pkgs+=" libncursesw6:ncurses-libs";;
            libstdc++.so*) pkgs+=" libstdc++6:libstdc++" ;; # C++ std lib 
            libtinfo.so*) pkgs+=" libtinfo6:ncurses-libs";;
            libz.so*) pkgs+=" zlib1g:zlib-ng-compat";;
            libzstd.so*) pkgs+=" libzstd1:libzstd";;
            *) echo "WARNING: unknown shared object $so" >&2 ;;
        esac
    done

    # The highest GLIBC_x.y any shipped binary references. That is the real libc6 floor, and
    # unlike the build host's installed version it is a property of what we are shipping.
    readelf_prog=${cross_host:+$cross_host-}readelf
    glibc_floor=$(find $BUILD/sfpi/compiler -type f -executable -exec file {} \; | \
                      sed -e '/ELF ..-bit /{s/:.*//;p}' -e d | \
                      xargs -r $readelf_prog --dyn-syms --wide 2>/dev/null | \
                      grep -oE 'GLIBC_[0-9]+(\.[0-9]+)+' | sed -e 's/GLIBC_//' | \
                      sort -V | tail -1)
    echo "INFO: highest GLIBC_* referenced: ${glibc_floor:-none}"

    case $sfpi_pkg in
        deb|rpm)
            echo "INFO: Building $sfpi_pkg package for $sfpi_dist distro kinds"
            fpm_options=(-s dir -n sfpi -C $BUILD/sfpi --prefix /opt/tenstorrent/sfpi)
            fpm_arch=native
            if [[ -n $sfpi_cross_arch ]]; then
                fpm_arch=$sfpi_cross_arch
            fi
            fpm_options+=(--architecture $fpm_arch)
            fpm_options+=(--license "Apache 2.0/GPL 2,3/LGPL 2.1")
            fpm_options+=(--url "https://github.com/tenstorrent/sfpi")
            fpm_options+=(--description "Tenstorrent SFPI compiler tools")
            if $tt_built; then
                fpm_options+=(--maintainer "Tenstorrent <support@tenstorrent.com>" \
                                           --vendor "Tenstorrent")
            else
                fpm_options+=(--maintainer Unmaintained --vendor Unknown)
            fi

            deb_deps=()
            rpm_dep=()

            for pkg in $pkgs
            do
                case $sfpi_dist in
                    debian)
                        # A floor taken from the build host's installed packages describes the
                        # builder, not the binaries: it refuses hosts that can run them
                        # perfectly well. sfpi 8.7.0 aarch64 asked for libstdc++6 >= 12.3.0 and
                        # so would not install on Debian 12 (12.2.0), though its binaries need
                        # no versioned GLIBCXX_* at all. Give libc6 the floor its symbols
                        # really require; every other package name already carries the SONAME
                        # major that is its ABI constraint (libstdc++6, libisl23, libmpfr6).
                        if [[ ${pkg/:*/} = libc6 ]]; then
                            version=$glibc_floor
                        else
                            version=
                        fi
                        ;;
                    fedora)
                        if version=$(rpm -q --qf '%{VERSION}' ${pkg/*:/} 2>/dev/null); then
                            :
                        fi
                        ;;
                    *)
                        version=
                        ;;
                esac
                if [[ -z "$version" ]]; then
                    echo "INFO: $pkg (unversioned)"
                    deb_deps+=(--depends "${pkg/:*/}")
                    rpm_deps+=(--depends "${pkg/*:/}")
                else
                    echo "INFO: $pkg >= $version"
                    deb_deps+=(--depends "${pkg/:*/} >= $version")
                    rpm_deps+=(--depends "${pkg/*:/} >= $version")
                fi
            done

            if [[ $sfpi_pkg = deb ]]; then
                # _ in version is verboten
                fpm -t deb -v "${sfpi_version//_/-}" "${fpm_options[@]}" "${deb_deps[@]}" \
                    -p $BUILD/release/$sfpi_filename.deb
                echo "INFO: Debian: $BUILD/release/$sfpi_filename.deb"
            elif [[ $sfpi_pkg = rpm ]]; then
                # - in version is verboten
                fpm -t rpm -v "${sfpi_version//-/_}" "${fpm_options[@]}" "${rpm_deps[@]}" \
                    -p $BUILD/release/$sfpi_filename.rpm \
                    --rpm-auto-add-directories --rpm-rpmbuild-define "_build_id_links none"
                echo "INFO: RPM: $BUILD/release/$sfpi_filename.rpm"
            fi
            sfpi_info HASH $BUILD/release/$sfpi_filename.$sfpi_pkg >>$version_file
            ;;
        *)
            echo "WARNING: Unknown packaging system on $sfpi_releaser" >&2
            ;;
    esac
fi
