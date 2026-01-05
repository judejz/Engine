# Copyright (c) 2025 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

function(merge_static_libs)
    cmake_parse_arguments(ARGS "" "TARGET_NAME" "INPUT_TARGETS" ${ARGN})
    if (NOT ARGS_TARGET_NAME)
        message(FATAL_ERROR "merge_static_libs: must specify TARGET_NAME!")
    endif()
    if (NOT ARGS_INPUT_TARGETS)
        message(FATAL_ERROR "merge_static_libs: must specify INPUT_TARGETS!")
    endif()

    set(TARGET_NAME ${ARGS_TARGET_NAME})
    set(INPUT_TARGETS ${ARGS_INPUT_TARGETS})
    list(APPEND STATIC_LIBS ${INPUT_TARGETS})

    function(_recursive_resolve_dependencies)
        cmake_parse_arguments(ARGS "" "INPUT_TARGET" "" ${ARGN})
        if (NOT ARGS_INPUT_TARGET)
            message(FATAL_ERROR "merge_static_libs: _recursive_resolve_dependencies: must specify INPUT_TARGET!")
        endif()
        set(INPUT_TARGET ${ARGS_INPUT_TARGET})

        set(_INPUT_LINK_LIBRARIES LINK_LIBRARIES)
        get_target_property(_INPUT_TYPE ${INPUT_TARGET} TYPE)
        if (${_INPUT_TYPE} STREQUAL "INTERFACE_LIBRARY")
            set(_INPUT_LINK_LIBRARIES INTERFACE_LINK_LIBRARIES)
        endif()
        get_target_property(PUBLIC_DEPENDENCIES ${INPUT_TARGET} ${_INPUT_LINK_LIBRARIES})
        foreach(DEPENDENCY IN LISTS PUBLIC_DEPENDENCIES)
            if (NOT TARGET ${DEPENDENCY})
                continue()
            endif()
            get_target_property(ALIAS ${DEPENDENCY} ALIASED_TARGET)
            if (TARGET ${ALIAS})
                set(DEPENDENCY ${ALIAS})
            endif()
            get_target_property(_TYPE ${DEPENDENCY} TYPE)
            if (${_TYPE} STREQUAL "STATIC_LIBRARY")
                list(APPEND STATIC_LIBS ${DEPENDENCY})
            endif()
            get_property(LIBRARY_IS_ADDED GLOBAL PROPERTY _${TARGET_NAME}_STATIC_BUNDLE_${DEPENDENCY})
            if (NOT LIBRARY_IS_ADDED)
                set_property(GLOBAL PROPERTY _${TARGET_NAME}_STATIC_BUNDLE_${DEPENDENCY} TRUE)
                _recursive_resolve_dependencies(INPUT_TARGET ${DEPENDENCY})
            endif()
        endforeach()
        set(STATIC_LIBS ${STATIC_LIBS} PARENT_SCOPE)
    endfunction()

    foreach(INPUT_TARGET IN LISTS INPUT_TARGETS)
        _recursive_resolve_dependencies(INPUT_TARGET ${INPUT_TARGET})
    endforeach()
    list(REMOVE_DUPLICATES STATIC_LIBS)

    set(TARGET_LIBRARY_FULL_NAME "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_STATIC_LIBRARY_PREFIX}${TARGET_NAME}${CMAKE_STATIC_LIBRARY_SUFFIX}")
    if (CMAKE_HOST_SYSTEM_NAME MATCHES "Linux")
        file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.ar.in "CREATE ${TARGET_LIBRARY_FULL_NAME}\n")
        foreach(STATIC_LIB IN LISTS STATIC_LIBS)
            file(APPEND ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.ar.in "ADDLIB $<TARGET_FILE:${STATIC_LIB}>\n")
        endforeach()
        file(APPEND ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.ar.in "SAVE\n")
        file(APPEND ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.ar.in "END\n")
        file(GENERATE
            OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.ar
            INPUT ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.ar.in)

        set(AR_TOOL ${CMAKE_AR})
        if (CMAKE_INTERPROCEDURAL_OPTIMIZATION)
            set(AR_TOOL ${CMAKE_CXX_COMPILER_AR})
        endif()

        add_custom_command(
            COMMAND ${AR_TOOL} -M < ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.ar
            OUTPUT ${TARGET_LIBRARY_FULL_NAME}
            COMMENT "Merging static libraries for ${TARGET_NAME} (${CMAKE_HOST_SYSTEM_NAME})"
            DEPENDS ${STATIC_LIBS}
            VERBATIM)
    elseif (CMAKE_HOST_SYSTEM_NAME MATCHES "Darwin")
        find_program(AR_TOOL libtool)
        foreach(STATIC_LIB IN LISTS STATIC_LIBS)
            list(APPEND STATIC_LIBS_FULL_NAMES $<TARGET_FILE:${STATIC_LIB}>)
        endforeach()
        add_custom_command(
            COMMAND ${AR_TOOL} -static -o ${TARGET_LIBRARY_FULL_NAME} ${STATIC_LIBS_FULL_NAMES}
            OUTPUT ${TARGET_LIBRARY_FULL_NAME}
            COMMENT "Merging static libraries for ${TARGET_NAME} (${CMAKE_HOST_SYSTEM_NAME})"
            DEPENDS ${STATIC_LIBS}
            VERBATIM)
    elseif (CMAKE_HOST_SYSTEM_NAME MATCHES "Windows")
        find_program(LIB_TOOL lib)

        foreach(STATIC_LIB IN LISTS STATIC_LIBS)
            list(APPEND STATIC_LIBS_FULL_NAMES $<TARGET_FILE:${STATIC_LIB}>)
        endforeach()
        add_custom_command(
            COMMAND ${LIB_TOOL} /NOLOGO /OUT:${TARGET_LIBRARY_FULL_NAME} ${STATIC_LIBS_FULL_NAMES}
            OUTPUT ${TARGET_LIBRARY_FULL_NAME}
            COMMENT "Merging static libraries for ${TARGET_NAME} (${CMAKE_HOST_SYSTEM_NAME})"
            DEPENDS ${STATIC_LIBS}
            VERBATIM)
    else()
        message(FATAL_ERROR "merge_static_libs: Unsupported system: ${CMAKE_HOST_SYSTEM_NAME}")
    endif()

    add_custom_target(_MERGED_${TARGET_NAME} ALL
        DEPENDS ${TARGET_LIBRARY_FULL_NAME}
        COMMENT "Building merged static library ${TARGET_NAME}")
    add_dependencies(_MERGED_${TARGET_NAME} ${INPUT_TARGETS})

    add_library(${TARGET_NAME} STATIC IMPORTED GLOBAL)
    foreach(INPUT_TARGET IN LISTS INPUT_TARGETS)
        list(APPEND INPUT_TARGETS_INCLUDE_DIRECTORIES $<TARGET_PROPERTY:${INPUT_TARGET},INTERFACE_INCLUDE_DIRECTORIES>)
    endforeach()

    set_target_properties(${TARGET_NAME} PROPERTIES
        IMPORTED_LOCATION ${TARGET_LIBRARY_FULL_NAME}
        INTERFACE_INCLUDE_DIRECTORIES "${INPUT_TARGETS_INCLUDE_DIRECTORIES}")
    add_dependencies(${TARGET_NAME} _MERGED_${TARGET_NAME})

    install(
        FILES ${TARGET_LIBRARY_FULL_NAME}
        DESTINATION ${CMAKE_INSTALL_LIBDIR}
        OPTIONAL)
endfunction()
