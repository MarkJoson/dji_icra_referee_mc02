set(RM_TEST_NAMES
    test_endian_ringbuf_mempool
    test_event_bus
    test_stimer
    test_kvstore
    test_crypto
    test_osal_log_proc
    test_proto_frame_router
    test_atca_security
    test_sysparam_robot_cfg
    test_power_shooter
    test_game_hp_engine
)

if(RM_USE_MOCK_HAL)
    list(APPEND RM_TEST_NAMES
        test_mock_hal
        test_proto_integration
        test_proto_tx_race
        test_armor_ir_camera
        test_module_mon
        test_light_mgr
        test_student_if_autotest_linktest
        test_hmi
        test_app_full_lifecycle
        test_fix_batch2
        test_fix_batch3_hmi
        test_fix_batch3_l4)
endif()

foreach(rm_test ${RM_TEST_NAMES})
    add_executable(${rm_test} ${rm_test}.c)
    target_link_libraries(${rm_test} PRIVATE rm_v2)
    target_compile_definitions(${rm_test} PRIVATE
        _POSIX_C_SOURCE=200809L
        _GNU_SOURCE
        RM_TEST_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../fixtures")
    if(RM_USE_MOCK_HAL)
        target_compile_definitions(${rm_test} PRIVATE RM_TEST_MOCK_HAL=1)
    endif()
    rm_enable_warnings(${rm_test})
    add_test(NAME ${rm_test} COMMAND ${rm_test})
endforeach()

if(RM_ENABLE_HTTP_API)
    target_compile_definitions(test_sysparam_robot_cfg PRIVATE RM_TEST_HTTP_API=1)
    target_include_directories(test_sysparam_robot_cfg PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../third_party/mongoose)
endif()

if(RM_ENABLE_HTTP_API AND RM_USE_MOCK_HAL)
    find_package(Python3 COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_executable(api_fixture api_fixture.c)
        target_link_libraries(api_fixture PRIVATE rm_v2)
        rm_enable_warnings(api_fixture)
        add_test(NAME test_api_contract
                 COMMAND ${Python3_EXECUTABLE}
                         ${CMAKE_CURRENT_SOURCE_DIR}/test_api_contract.py
                         $<TARGET_FILE:api_fixture>)
        set_tests_properties(test_api_contract PROPERTIES TIMEOUT 25)
    endif()
endif()
