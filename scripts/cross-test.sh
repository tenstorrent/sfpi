#!/usr/bin/env bash

# Check that a toolchain built for another arch (build.sh --cross-arch)
# generates the same code as the native toolchain it was built with.
# Each source in tests/cross is compiled by both, for each Tensix CPU,
# and the disassembly compared. Unless this machine is that arch, the
# new toolchain runs under qemu-user, which must be registered with
# binfmt_misc (Debian's qemu-user-static does that).

set -eo pipefail
BIN="$(dirname "$0")"

if ! [[ "$BIN" -ef "scripts" ]]; then
    echo "run this script from repo's top directory" 1>&2
    exit 1
fi

cross_arch=
cpus="tt-wh-tensix tt-bh-tensix"
BUILD=

while [ "$#" -ne 0 ] ; do
    case "$1" in
        --cpus=*) cpus="${1#*=}" ;;
        --cross-arch=*) cross_arch="${1#*=}" ;;
        --dir=*) BUILD="${1#*=}" ;;
        -*) echo "Unknown option '$1'" >&2 ; exit 2 ;;
        *) break ;;
    esac
    shift
done
if [[ "$#" -ne 0 ]]; then
    echo "Unknown argument '$1'" >&2
    exit 2
fi
BUILD=${BUILD:-build${cross_arch:+-$cross_arch}}

if ! [[ -r $BUILD/cross ]]; then
    echo "$BUILD is not a --cross-arch build" >&2
    exit 1
fi
source $BUILD/cross
if [[ -n $cross_arch && $cross_arch != "$sfpi_cross_arch" ]]; then
    echo "$BUILD was built for $sfpi_cross_arch, not $cross_arch" >&2
    exit 1
fi

if [[ $(uname -m) != "$sfpi_cross_arch" ]]; then
    # The new toolchain's dynamic linker and libraries
    export QEMU_LD_PREFIX=${QEMU_LD_PREFIX:-/usr/$sfpi_cross_arch-linux-gnu}
fi
declare -A compiler=(
    [native]=$sfpi_native/compiler/bin/riscv-tt-elf-g++
    [cross]=$BUILD/sfpi/compiler/bin/riscv-tt-elf-g++
)
for tc in native cross; do
    if ! ${compiler[$tc]} -dumpversion >/dev/null 2>&1; then
        echo "${compiler[$tc]} does not run on this machine" >&2
        exit 1
    fi
done
objdump=$sfpi_native/compiler/bin/riscv-tt-elf-objdump

# Results go with the other test results, named like build.sh's
eval $(cat $BUILD/version $BUILD/cross | $BIN/sfpi-info.sh DIST)
tests=$BUILD/tests
results=$tests/cross-${sfpi_arch}_${sfpi_dist}
work=$BUILD/cross-test
rm -rf $work $results.{sum,log}
mkdir -p $work $tests
for src in tests/cross/*.cc; do
    name=$(basename $src .cc)
    for cpu in $cpus; do
        for tc in native cross; do
            out=$work/$name-$cpu-$tc
            (set -x; ${compiler[$tc]} -mcpu=$cpu -O3 -flto \
                 -I $BUILD/sfpi/include $src -o $out.elf) 2>&1 | tee -a $results.log
            # Skip the header, which names the file
            $objdump -d $out.elf | tail -n +3 >$out.dis
        done
        if diff -u $work/$name-$cpu-{native,cross}.dis | tee -a $results.log; then
            result=PASS
        else
            result=FAIL
        fi
        echo "$result: $name $cpu" | tee -a $results.log $results.sum
    done
done
if grep -q '^FAIL:' $results.sum; then
    echo "ERROR: Code differs from the native toolchain's, see $results.log" >&2
    exit 1
fi
