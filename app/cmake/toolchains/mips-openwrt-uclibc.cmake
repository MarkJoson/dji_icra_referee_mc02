# RM MC02 v2 - MIPS32r2 big-endian uClibc cross toolchain.
# Location: app/cmake/toolchains/mips-openwrt-uclibc.cmake
#
# The OpenWrt SDK is located through:
#   1. $MC02_SDK (may point at the SDK root or at the repository root)
#   2. <repo>/tools/toolchain/sdk (three levels above the toolchain directory)
#
# No absolute host path is ever embedded in the build files.

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR mips)

# Never let host-side CFLAGS (e.g. conda's x86 tuning flags) leak into the
# cross compiler command line.
foreach(_rm_env_flag CFLAGS CPPFLAGS CXXFLAGS LDFLAGS)
    unset(ENV{${_rm_env_flag}})
endforeach()

set(RM_SDK "$ENV{MC02_SDK}")

# Allow MC02_SDK to name the repository root rather than the SDK directory.
if(RM_SDK AND NOT EXISTS "${RM_SDK}/staging_dir")
    if(EXISTS "${RM_SDK}/tools/toolchain/sdk/staging_dir")
        set(RM_SDK "${RM_SDK}/tools/toolchain/sdk")
    endif()
endif()

if(NOT RM_SDK)
    get_filename_component(RM_SDK
        "${CMAKE_CURRENT_LIST_DIR}/../../../tools/toolchain/sdk" ABSOLUTE)
endif()

if(NOT RM_SDK OR NOT EXISTS "${RM_SDK}/staging_dir")
    message(FATAL_ERROR
        "MC02 SDK not found. Set MC02_SDK to the OpenWrt SDK directory "
        "(containing staging_dir/) or place it at tools/toolchain/sdk.")
endif()

# Discover the exact toolchain/target directory names instead of hardcoding
# the GCC 4.8.3 / uClibc 0.9.33.2 spelling.
file(GLOB _rm_toolchain_dirs
    "${RM_SDK}/staging_dir/toolchain-mips_34kc_gcc-*_uClibc-*")
list(SORT _rm_toolchain_dirs)
list(LENGTH _rm_toolchain_dirs _rm_toolchain_count)
if(_rm_toolchain_count LESS 1)
    message(FATAL_ERROR "No toolchain-mips_34kc_gcc-*_uClibc-* under ${RM_SDK}/staging_dir")
endif()
list(GET _rm_toolchain_dirs 0 RM_TOOLCHAIN_DIR)

file(GLOB _rm_target_dirs
    "${RM_SDK}/staging_dir/target-mips_34kc_uClibc-*")
list(SORT _rm_target_dirs)
list(LENGTH _rm_target_dirs _rm_target_count)
if(_rm_target_count LESS 1)
    message(FATAL_ERROR "No target-mips_34kc_uClibc-* under ${RM_SDK}/staging_dir")
endif()
list(GET _rm_target_dirs 0 RM_TARGET_DIR)

set(RM_TARGET_GCC
    "${RM_TOOLCHAIN_DIR}/bin/mips-openwrt-linux-uclibc-gcc")

# The OpenWrt GCC driver needs STAGING_DIR in its *build-time* environment.
# Configure-time set(ENV{...}) is not inherited by the generated build
# rules, so route the compiler through a tiny generated wrapper.
set(RM_CC_WRAPPER "${CMAKE_BINARY_DIR}/rm-mips-uclibc-gcc")
file(WRITE "${RM_CC_WRAPPER}"
    "#!/bin/sh\nSTAGING_DIR=\"${RM_TARGET_DIR}\"\nexport STAGING_DIR\nexec \"${RM_TARGET_GCC}\" \"$@\"\n")
execute_process(COMMAND chmod 755 "${RM_CC_WRAPPER}")

set(CMAKE_C_COMPILER
    "${RM_CC_WRAPPER}"
    CACHE FILEPATH "MC02 cross compiler" FORCE)
set(CMAKE_CXX_COMPILER
    "${RM_TOOLCHAIN_DIR}/bin/mips-openwrt-linux-uclibc-g++"
    CACHE FILEPATH "MC02 cross compiler (C++)" FORCE)
set(CMAKE_AR
    "${RM_TOOLCHAIN_DIR}/bin/mips-openwrt-linux-uclibc-ar"
    CACHE FILEPATH "MC02 cross archiver" FORCE)
set(CMAKE_RANLIB
    "${RM_TOOLCHAIN_DIR}/bin/mips-openwrt-linux-uclibc-ranlib"
    CACHE FILEPATH "MC02 cross ranlib" FORCE)

set(ENV{STAGING_DIR} "${RM_TARGET_DIR}")

set(CMAKE_FIND_ROOT_PATH
    "${RM_TARGET_DIR}"
    "${RM_TOOLCHAIN_DIR}")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# Required target ABI flags: MIPS32r2, big endian, soft float, C99/POSIX.
# -fstack-protector is only enabled when the SDK actually ships libssp
# (this uClibc sysroot does not, and GCC 4.8 has no -strong variant).
file(GLOB_RECURSE _rm_libssp
    "${RM_TOOLCHAIN_DIR}/lib*/libssp*"
    "${RM_TARGET_DIR}/lib/libssp*"
    "${RM_TARGET_DIR}/usr/lib/libssp*")
set(RM_STACK_PROTECTOR_FLAG "")
if(_rm_libssp)
    set(RM_STACK_PROTECTOR_FLAG "-fstack-protector")
endif()

set(CMAKE_C_FLAGS_INIT
    "-std=gnu99 -O2 -msoft-float -mips32r2 -EB -D_POSIX_C_SOURCE=200809L -D_GNU_SOURCE ${RM_STACK_PROTECTOR_FLAG}")
set(CMAKE_EXE_LINKER_FLAGS_INIT "")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "")
