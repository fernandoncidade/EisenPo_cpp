# SPDX-License-Identifier: AGPL-3.0-only
# SPDX-FileCopyrightText: 2025-2026 Fernando Nillsson Cidade
cmake_minimum_required(VERSION 3.28)

if(POLICY CMP0138)
    cmake_policy(SET CMP0138 NEW)
endif()

# Shared static library containing all host, module, UI, model, and utility code (excluding main.cpp).
set(EISENPO_TEST_CORE_SOURCES)
foreach(_src IN LISTS EISENHOWER_HOST_LIB_SOURCES)
    if(IS_ABSOLUTE "${_src}")
        list(APPEND EISENPO_TEST_CORE_SOURCES "${_src}")
    else()
        list(APPEND EISENPO_TEST_CORE_SOURCES "${CMAKE_SOURCE_DIR}/${_src}")
    endif()
endforeach()

add_library(EisenPoTestCore STATIC
    ${EISENPO_TEST_CORE_SOURCES}
)

target_include_directories(EisenPoTestCore
    PUBLIC
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(EisenPoTestCore
    PUBLIC
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Multimedia
        Qt6::Sql
        Advapi32
        User32
)

if(EISENPO_ENABLE_GANTT_HTTP_API)
    target_link_libraries(EisenPoTestCore PUBLIC Qt6::Network)
    target_compile_definitions(EisenPoTestCore PUBLIC EISENPO_GANTT_HTTP_API_ENABLED=1)
endif()

if(EISENPO_COMMUNITY_BUILD)
    target_compile_definitions(EisenPoTestCore PUBLIC EISENPO_COMMUNITY_BUILD=1)
endif()

eisenhower_apply_performance_options(EisenPoTestCore)

if(MSVC)
    target_compile_options(EisenPoTestCore PRIVATE /bigobj)
endif()

get_filename_component(EISENPO_TEST_QT6_PREFIX_DIR "${Qt6_DIR}/../../.." ABSOLUTE)

set(EISENPO_TEST_TARGETS)

function(eisenpo_add_qt_test TARGET_NAME SOURCE_FILE)
    add_executable(${TARGET_NAME} ${SOURCE_FILE})

    target_link_libraries(${TARGET_NAME}
        PRIVATE
            EisenPoTestCore
            Qt6::Test
    )

    target_include_directories(${TARGET_NAME}
        PRIVATE
            ${CMAKE_SOURCE_DIR}
            ${CMAKE_CURRENT_SOURCE_DIR}
    )

    target_compile_definitions(${TARGET_NAME}
        PRIVATE
            EISENPO_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
            EISENPO_BUILD_DIR="${CMAKE_BINARY_DIR}"
            EISENPO_TOOLCHAIN_SUFFIX="${EISENHOWER_BUILD_TOOLCHAIN_SUFFIX}"
    )

    eisenhower_apply_performance_options(${TARGET_NAME})

    if(MSVC)
        target_compile_options(${TARGET_NAME} PRIVATE /bigobj)
    endif()

    add_test(NAME ${TARGET_NAME} COMMAND $<TARGET_FILE:${TARGET_NAME}>)

    set_tests_properties(${TARGET_NAME} PROPERTIES
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        TIMEOUT 120
    )

    if(WIN32)
        set(_test_env_mod "PATH=path_list_prepend:${EISENPO_TEST_QT6_PREFIX_DIR}/bin")
        if(MINGW AND EISENHOWER_MINGW_BIN_DIR)
            list(APPEND _test_env_mod "PATH=path_list_prepend:${EISENHOWER_MINGW_BIN_DIR}")
        endif()

        set_tests_properties(${TARGET_NAME} PROPERTIES
            ENVIRONMENT
                "QT_QPA_PLATFORM=offscreen;QT_PLUGIN_PATH=${EISENPO_TEST_QT6_PREFIX_DIR}/plugins;QT_LOGGING_RULES=qt.qpa.plugin=false;EISENPO_SKIP_FIRST_RUN_TERMS=1"
            ENVIRONMENT_MODIFICATION
                "${_test_env_mod}"
        )
    else()
        set_tests_properties(${TARGET_NAME} PROPERTIES
            ENVIRONMENT
                "QT_QPA_PLATFORM=offscreen;QT_PLUGIN_PATH=${EISENPO_TEST_QT6_PREFIX_DIR}/plugins;EISENPO_SKIP_FIRST_RUN_TERMS=1"
        )
    endif()

    set(EISENPO_TEST_TARGETS ${EISENPO_TEST_TARGETS} ${TARGET_NAME} PARENT_SCOPE)
endfunction()

eisenpo_add_qt_test(test_core_utils                 test_core_utils.cpp)
eisenpo_add_qt_test(test_store_models               test_store_models.cpp)
eisenpo_add_qt_test(test_ui_host                    test_ui_host.cpp)
eisenpo_add_qt_test(test_first_run_and_compliance   test_first_run_and_compliance.cpp)
eisenpo_add_qt_test(test_module_pomodoro            test_module_pomodoro.cpp)
eisenpo_add_qt_test(test_module_feynman             test_module_feynman.cpp)
eisenpo_add_qt_test(test_module_agenda              test_module_agenda.cpp)
eisenpo_add_qt_test(test_module_gantt               test_module_gantt.cpp)
eisenpo_add_qt_test(test_frameworks_integrity       test_frameworks_integrity.cpp)

add_custom_target(EisenPoTestSuite
    DEPENDS ${EISENPO_TEST_TARGETS}
    COMMENT "Built complete EisenPo Qt Test suite (no external distribution)"
)
