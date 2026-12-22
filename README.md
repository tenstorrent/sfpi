SFPI: Tenstorrent SFPU programming interface
============================================

This repo contains SFPI.

* sfpi header files in `include`
* TT-enhanced RISC-V `binutils` in binutils (2.47)
* TT-enhanced RISC-V `gcc` in gcc (16.2)
* standard newlib in `newlib` submodule (4.6.0)
* standard qemu cloned on demand
* build and release scripts in `scripts`

GCC, Binutils, Newlib and Qemu are (naturally) released under their
own licenses.

The release versioning here is simply an integral version
numbering. The major version /does not/ indicate API breaking
changes. It will be incremented when updating the compiler to a new
upstream version. (There may be other reasons to increment.)

### Reporting a Bug

**For any issues with this software please file an issue at
`https://github.com/tenstorrent/tt-metal`, and mark it with an `sfpi`
label. Do not try to file a report in this repo.**

If you are reporting when using `tt-metal`, please follow the following
procedure to obtain a reproducible test case:

* Enable some logging:
```
export TT_METAL_LOG_KERNELS_COMPILE_COMMANDS=1 TT_METAL_KERNEL_MAP=1 
export TT_METAL_LOGGER_LEVEL=info TT_METAL_LOGGER_TYPES=BuildKernels,LLRuntime 
export TT_METAL_LOGGER_FILE=$(pwd)/logger.log
```

* Run your program or test, capturing the output: `pytest ... |& tee bug.log`
* Copy the log files: `cp logger.log bug.log ~/.cache/tt-metal-cache`
* Create a tarball of `tt-metal-cache`: `tar czf bug.tgz -C ~/.cache tt-metal-cache`
* Attach that tarball to your bug report.
* Please describe what the bug is (in excrutiating detail).

If you're doing something different, add `-save-temps=obj
-fdump-tree-all -fdump-rtl-all` to the compilation line.  Tar up the
intermediate files so-produced and record the command line you used.

In either case, also determine the version of the compiler you are using:
```
path/to/install/sfpi/compiler/bin/riscv-tt-elf-g++ --version
```

**Remember, I am unlikely to be familiar with your problem domain. I do
not have your header files. It's probably difficult, if not impossible,
to reproduce your development environment.**

### User Documentation

https://docs.tenstorrent.com/tt-metal/latest/tt-metalium/tt_metal/apis/kernel_apis/sfpu/llk.html

### Obtaining Full Source

The Github-provided source tarballs (sfpi-$VERSION.tar) do not
contain the submodule source code. To obtain the full sources:

* Clone the sfpi repo: `git clone https://github.com/tenstorrent/sfpi.git`
* Enter the repo: `cd sfpi`
* Checkout the release using the tag: `git checkout $VERSION`
* Update the submodules: `git submodule update --depth 1 --init --recursive`

In the binary releases, you may examine `sfpi/README.md`, which lists
the submodules, their locations and hashes.

### Building

1) Clone the sfpi repo, & initialize submodules:
```
  git clone git@github.com:tenstorrent/sfpi.git
  git submodule update --init --recursive
```

2) Build the compiler:
```
  scripts/build.sh
```

  This will configure and build using the toplevel `configure` and
  `Makefile.in`, which originate from the RISC-V repo
  (`https://github.com/riscv-collab/riscv-gnu-toolchain`). The build is
  performed in a `build` subdirectory and a `hashes.pre` file is
  created there to record the source tree state at the start of a
  build. When making a release, you will want this to match upstream
  committed sources. If you want to build in a different subdirectory
  use the `--dir=$DIR` option.

  You may add a `--checking=VALUE` option to control gcc's checking --
  see gcc's documentation.  The default is `release`. Note this does
  not control how gcc itself is optimized (which is usually `-O2`).

  If the build is interrupted, you can of course enter the appropriate
  subdirectory and manually resume after correcting the problem --
  such build would not be suitable for releasing though.

  See below about the various `--test` options that may also be used.

  To build a toolchain that runs on another kind of Linux machine,
  for instance riscv64, add `--cross-arch=$ARCH`. The build is then
  in `build-$ARCH` by default:

```
  scripts/build.sh --cross-arch=riscv64
```

  This needs a cross compiler for that machine (`$ARCH-linux-gnu-gcc`
  and friends, for instance Debian's `gcc-riscv64-linux-gnu` and
  `g++-riscv64-linux-gnu`), and a toolchain of the same kind for this
  machine, the native toolchain. That compiles the Tensix libraries
  and provides newlib, much as a base release does for an
  incremental build. By default the most recent native release is
  used, if it is the same gcc version as the sources; otherwise a
  native toolchain is built first, in `build-$ARCH/native-build`.
  `--native=$TXZ` names one to use instead, such as a release built
  from the same sources (a directory holding it, or an unpacked
  `sfpi` directory, will also do). gmp, mpfr and mpc are built for
  that machine in the tree (`gcc/contrib/download_prerequisites` is
  run if needed). Such a toolchain cannot be tested here, nor has it
  gdb or the simulator. Instead, `scripts/cross-test.sh
  --cross-arch=$ARCH` runs it under qemu-user (Debian's
  `qemu-user-static`) and checks that it generates the same code as
  the native toolchain for the sources in `tests/cross`.
  `scripts/release.sh --cross-arch=$ARCH` packages it, as a `.txz`
  and a `.deb` or `.rpm` for that machine.

3) Create a release

  * Build a release as described above.

  * Create the release artifacts:

```
  scripts/release.sh
```

  The same `--dir=$DIR` option as the build script is accepted. It
  will verify the source hashes are unchanged from when the build
  started. You may override this check with the `--force` option, but
  /be careful/.

  A `.txz` tarball will be created in a `release` directory, along
  with `.deb` or `.rpm` packages. Also a `.version` file is created.

4) Making the release available (from github)

  Create an `sfpi-version-$VERSION` file from the hash files generated during
  the release process (you may have several, by building and
  releasing on several hosts):

```
  scripts/sfpi-info.sh MERGE $VERSION_FILES >sfpi-version-$VERSION
```

  Where `$VERSION_FILES` are the `.version` files created by one or
  more releases.  You will probably have to edit the created file to
  adjust the sfpi_url value.

  Upload the release files, and the sfpi-version-$VERSION` file, to a
  github release. You'll want to set the version tag to be the same as
  the version string created during the build process (and mentioned
  in the sfpi-version file)

  Users may automate downloading by augmenting their cmake `CMakeLists.txt`
  file with something like:
```
# sfpi-info.sh generates a cmake script, which we include just below.
execute_process(
    COMMAND
        PATH_TO/sfpi-info.sh CMAKE txz
    OUTPUT_FILE ${SFPI_BASE}/sfpi-version.cmake
    COMMAND_ERROR_IS_FATAL ANY
)
# sfpi-info.sh sources sfpi-version, if either changes we should reconfigure
set_property(
    DIRECTORY
    APPEND
    PROPERTY
        CMAKE_CONFIGURE_DEPENDS
            "PATH_TO/sfpi-info.sh;../sfpi-version"
)
# this script sets a bunch of variables of the form SFPI_snake_case_name
include(${SFPI_BASE}/sfpi-version.cmake)
if(NOT "${SFPI_hash}" STREQUAL "")
    # download a toolchain
    include(FetchContent)
    FetchContent_Declare(
        sfpi
        URL
            "${SFPI_url}/${SFPI_filename}"
        URL_HASH "${SFPI_HASHTYPE}=${SFPI_hash}"
        SOURCE_DIR
        "${SFPI_BASE}/sfpi"
    )
    FetchContent_MakeAvailable(sfpi)
else()
    message(FATAL "No downloadable SFPI tarball for ${SFPI_arch} ${SFPI_dist}")
endif()
```

Refer to cmake documentation for further information about
`FetchContent`, `FetchContent_Declare` and
`FetchContent_MakeAvailable`.

A variant of this mechanism is used by Tenstorent's `tt-metal` repo
-- see `tt_metal/sfpi-info.sh` and its uses in
`tt_metal/hw/CMakeLists.txt` & `install_dependencies.sh`.

To download from a shell script use:
```
eval $(path/to/sfpi-info.sh SHELL [$pkg])
```

where `$pkg` is the desired package type (defaults to your system's
package format). This will set a bunch of `sfpi_foo` variables your
script may examine.

5) Running the toolchain test suites:
```
  scripts/build.sh --test
```

This will build qemu component, and then run the testsuites.

If you just want a binutils or gcc:
```
  scripts/build.sh --test-binutils
```
or
```
  scripts/build.sh --test-gcc
```

After the dejagnu tests have executed, the summary files (`$tool.sum`)
are post processed using local xfail files in the `xfails`
directory. This filters out additional fails that are due to
limitations of the test environment or deemed expected for some other
reason. The post processed files are placed in a `build/tests` directory,
the originals are left unchanged.

Note that these dejagnu test runs are idempotent. If you want to
repeat a test run you will need to delete the stamp file in
`build/stamps` (`check-binutils-newlib` or `check-gcc-newlib`). Note
that the post processing is run each time, and thus the processed
summary files will change if the xfail files are adjusted.

6) Running the TT-specific parts of the toolchain tests.
```
  scripts/build.sh --test-tt
```

This will run just the tt-specific subdirectories of the compiler
testsuites.  The summary files are copied to the build directory /but/
are not post processed as described above. Unlike running the full
testsuite, this operation is /not/ idempotent -- there is no need to
delete a stamp file to rerun them.

7) Running the gcc testsuite with specific options:
```
PATH=$(pwd)/build/sfpi/compiler/bin:$(pwd)/build/infra/bin:$PATH \
make -C build/build-gcc-newlib-stage2/gcc check-gcc \
    "RUNTESTFLAGS=--target_board=riscv-sim/mcpu=tt-bh"
```

Alter the value passed to RUNTESTFLAGS as desired, for instance
`riscv-sim/mcpu=tt-wh`.  Add `-v` options to get more logging to the
resulting dejagnu log file.

8) Procedure for updating from upstream:

* checkout the `upstream' branch
* rm -rf the contents of binutils or gcc, whichever is being updated
* checkout the upstream release from the upstream repo
* move all the files from that checkout to the gcc or binutils subdirectory *except* the .git-related directories and/or files
* commit that, recording the release information and the original hash
* make a note of the hash of the most recent prior update from upstream

* switch to a newly-created merge branch
* generate a diff of the contents of the gcc or binutils directory from the most-recent update to HEAD.
* remove the gcc or binutils contents (yes, really)
* copy the new contents of the upstream branch to the now-empty directory (the contents you just committed to the upstream branch).
* commit that baseline
* apply the patch, fixup any rejects, verify it works. You might want to do this in several commits.
* flatten this series of commits to a single commit. Record the version updated to and original upstream hash. This flattening preserves the development history that we care about (ours, not upstream's).
* merge it to main (via a PR)

Note: previous updates were when binutils and gcc were submodules, so they don't show up in the history of this repo. Those updates were:

* binutils: binutils-2_47 (6ce87bbc521)

* gcc: releases/gcc-16.2.0 (78d4ac73dd3)
