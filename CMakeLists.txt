cmake_minimum_required(VERSION 3.16.0)

# project.cmake resolves PYTHON, but the generator below has to run before it.
# idf.py passes -DPYTHON; a bare cmake configure (IDEs, CI scripts) does not, so
# follow ESP-IDF's own order and then fall back to its virtualenv.
if(PYTHON)
    set(_pre_project_python "${PYTHON}")
elseif(NOT "$ENV{PYTHON}" STREQUAL "")
    set(_pre_project_python "$ENV{PYTHON}")
elseif(NOT "$ENV{IDF_PYTHON_ENV_PATH}" STREQUAL "")
    if(CMAKE_HOST_WIN32)
        set(_pre_project_python "$ENV{IDF_PYTHON_ENV_PATH}/Scripts/python.exe")
    else()
        set(_pre_project_python "$ENV{IDF_PYTHON_ENV_PATH}/bin/python")
    endif()
else()
    set(_pre_project_python "python3")
endif()

# Generate secrets.cmake from secrets.json if it exists
execute_process(
    COMMAND ${_pre_project_python} ${CMAKE_CURRENT_SOURCE_DIR}/generate_secrets_cmake.py
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    RESULT_VARIABLE _generate_secrets_result
)
# Fail the configure step rather than building against a stale secrets.cmake or
# custom_ca.pem when the generator rejected something in secrets.json.
if(NOT _generate_secrets_result EQUAL 0)
    message(FATAL_ERROR "generate_secrets_cmake.py failed (exit ${_generate_secrets_result}); see output above")
endif()

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(firmware)

# Generate LittleFS image from webui/ directory and flash it to the "webui" partition.
# The webui/ directory must exist (even if empty) for this to work.
# Skip on boards whose partition table has no "webui" partition (e.g. 4 MB devices).
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/webui")
    partition_table_get_partition_info(webui_size "--partition-name webui" "size")
    if(webui_size)
        littlefs_create_partition_image(webui webui FLASH_IN_PROJECT)
    else()
        message(STATUS "No 'webui' partition in partition table — skipping LittleFS image")
    endif()
endif()
