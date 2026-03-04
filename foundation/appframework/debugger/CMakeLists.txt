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

cmake_minimum_required(VERSION 3.22.1)
project(debugger CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(GRPC_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/grpc CACHE PATH "grpc source directory")
set(GRPC_HOST_BUILD OFF CACHE BOOL "Build grpc host build")

find_program(CCACHE_FOUND ccache)
if(CCACHE_FOUND)
    message(STATUS "Found ccache: ${CCACHE_FOUND}")
    set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE ccache)
    set_property(GLOBAL PROPERTY RULE_LAUNCH_LINK ccache)
endif(CCACHE_FOUND)

if(NOT GRPC_HOST_BUILD)
    set(RUN_HAVE_POSIX_REGEX OFF)
    set(RUN_HAVE_STEADY_CLOCK OFF)
    set(RUN_HAVE_STD_REGEX OFF)
    set(protobuf_BUILD_PROTOC_BINARIES OFF)
    set(gRPC_BUILD_CODEGEN OFF)
    set(gRPC_USE_PROTO_LITE ON CACHE BOOL "Use the protobuf-lite library")
    set(protobuf_MODULE_COMPATIBLE ON CACHE BOOL "")
    set(protobuf_DISABLE_RTTI ON CACHE BOOL "Remove runtime type information in the binaries" FORCE)
    set(gRPC_USE_SYSTEMD OFF CACHE BOOL "Use systemd for notifications")
else()
    set(gRPC_INSTALL ON CACHE BOOL "" FORCE)
endif()

set(ABSL_ENABLE_INSTALL ON)
set(ABSL_PROPAGATE_CXX_STD ON)
find_package(Threads REQUIRED)
add_subdirectory(${GRPC_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR}/third_party/grpc)
if (NOT GRPC_HOST_BUILD)
    set(_PROTOBUF_LIBPROTOBUF ${_gRPC_PROTOBUF_LIBRARIES})
    set(_GRPC_GRPCPP grpc++)

    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/merge_static_libs.cmake)
    merge_static_libs(
        TARGET_NAME grpc_merge_static
        INPUT_TARGETS ${_GRPC_GRPCPP} ${_PROTOBUF_LIBPROTOBUF}
    )
endif()