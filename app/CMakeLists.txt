cmake_minimum_required(VERSION 3.13)

# The host reference build must use the system GCC (the interaction shell may
# inject a conda compiler through PATH).  An explicit CC/toolchain wins.
if(NOT DEFINED CMAKE_C_COMPILER AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    if(EXISTS "/usr/bin/gcc")
        set(CMAKE_C_COMPILER "/usr/bin/gcc")
    endif()
endif()

project(rm_mc02_v2 C)

option(RM_ENABLE_TESTS "Build host unit tests" ON)
option(RM_ENABLE_SANITIZERS "Build host tests with ASan/UBSan" OFF)
option(RM_USE_MOCK_HAL "Use the in-memory mock HAL instead of Linux devices" OFF)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(compiler_warnings)

# Sanitizers must be enabled before any target is created so both the library
# and the test executables are instrumented.
if(RM_ENABLE_SANITIZERS)
    if(CMAKE_CROSSCOMPILING)
        message(WARNING "RM_ENABLE_SANITIZERS is ignored for cross builds")
    else()
        add_compile_options(-fsanitize=address,undefined
                            -fno-omit-frame-pointer -g)
        add_link_options(-fsanitize=address,undefined)
    endif()
endif()

set(RM_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")

set(RM_SOURCES
    src/osal/osal_posix.c
    src/osal/proc_exec.c
    src/core/ringbuf.c
    src/core/mempool.c
    src/core/event_bus.c
    src/core/stimer.c
    src/core/kvstore.c
    src/core/log.c
    src/crypto/crc.c
    src/crypto/sha256.c
    src/crypto/aes_ctr.c
    src/crypto/tea_cfb.c
    src/proto/frame_codec.c
    src/proto/cipher.c
    src/proto/router.c
    src/proto/cmd_dispatch.c
    src/proto/tx_scheduler.c
    src/proto/transport_mux.c
    src/proto/engine.c
    src/proto/link_test.c
    src/security/atca/atca_cmd.c
    src/security/atca/atca_transport.c
    src/security/atca/atcab.c
    src/security/atca/atcah.c
    src/security/atca/atsha_service.c
    src/domain/sysparam.c
    src/domain/robot_cfg.c
    src/domain/power_shooter.c
    src/domain/game_state.c
    src/domain/game_mon.c
    src/domain/hp_engine.c
    src/domain/armor_ir.c
    src/domain/camera_vtm.c
    src/domain/module_mon.c
    src/domain/light_mgr.c
    src/hal/hal_key.c
    src/hal/hal_sysparse.c
    src/app/student_if.c
    src/app/autotest/autotest.c
    src/app/linktest.c
    src/app/supervisor.c
    src/app/sys_housekeep.c
    src/app/hmi/ui_canvas.c
    src/app/hmi/ui_font_cn_data.c
    src/app/hmi/ui_i18n.c
    src/app/hmi/ui_navigator.c
    src/app/hmi/ui_pages.c
    src/app/hmi/ui_hmi.c
)

if(RM_USE_MOCK_HAL)
    list(APPEND RM_SOURCES
        src/hal/mock/hal_mock.c)
else()
    list(APPEND RM_SOURCES
        src/hal/linux/hal_linux.c
        src/hal/linux/hal_linux_devs.c
        src/hal/linux/hal_linux_sys.c)
endif()

add_library(rm_v2 STATIC ${RM_SOURCES})
target_include_directories(rm_v2 PUBLIC "${RM_INCLUDE_DIR}")
target_compile_definitions(rm_v2 PRIVATE
    _POSIX_C_SOURCE=200809L
    _GNU_SOURCE)
rm_enable_warnings(rm_v2)

find_package(Threads REQUIRED)
target_link_libraries(rm_v2 PUBLIC Threads::Threads m)

# Full application executable for both the host test build and the MIPS
# target (build/app/{host,mips}/wifiapp_v2).
add_executable(wifiapp_v2 src/main.c)
target_link_libraries(wifiapp_v2 PRIVATE rm_v2)
target_compile_definitions(wifiapp_v2 PRIVATE
    _POSIX_C_SOURCE=200809L
    _GNU_SOURCE)
rm_enable_warnings(wifiapp_v2)

if(RM_ENABLE_TESTS)
    if(CMAKE_CROSSCOMPILING)
        message(STATUS "RM_ENABLE_TESTS ignored for cross builds")
    else()
        enable_testing()
        add_subdirectory(tests/unit)
    endif()
endif()
