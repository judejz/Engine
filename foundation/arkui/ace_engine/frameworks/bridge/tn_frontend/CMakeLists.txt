cmake_minimum_required(VERSION 3.22.1)
project(tn_frontend)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TN_FRONTEND_SOURCES
        # api
        api/native_gesture_api.cpp
        api/native_node_api.cpp
        # event
        event/click_obj.cpp
        event/event_factory.cpp
        event/event_receiver.cpp
        event/gesture_obj.cpp
        event/image_obj.cpp
        event/input_obj.cpp
        event/node_event_handler.cpp
        event/scroll_obj.cpp
        event/swiper_obj.cpp
        event/touch_obj.cpp
        # image_wrapper
        image_wrapper/default_image_wrapper.cpp
        image_wrapper/image_loader.cpp
        image_wrapper/image_wrapper_factory.cpp
        image_wrapper/jd_image_wrapper.cpp
        # render
        render/custom_view_node.cpp
        render/image_node.cpp
        render/input_node.cpp
        render/list_item_node.cpp
        render/list_node.cpp
        render/list_node_adapter.cpp
        render/render_node.cpp
        render/render_node_register.cpp
        render/rich_text_node.cpp
        render/scroll_node.cpp
        render/stack_node.cpp
        render/swiper_node.cpp
        render/text_base_node.cpp
        render/text_node.cpp
        # task_executor
        task_executor/napi_task_runner.cpp
        task_executor/task_executor.cpp
        task_executor/task_utils.cpp
        # timer
        timer/ui_timer.cpp
        # utility
        utility/device_info.cpp
        utility/font_collector.cpp
        utility/image_info_cache.cpp
        utility/image_utils.cpp
        utility/utils.cpp
)

add_library(tn_frontend STATIC ${TN_FRONTEND_SOURCES})

target_include_directories(tn_frontend PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/pipeline/include
    ${CMAKE_CURRENT_SOURCE_DIR}/utils
)

if(USE_SELF_RENDERING_PIPELINE)
    message(STATUS "USE_SELF_RENDERING_PIPELINE is enabled")
    add_definitions(-DUSE_SELF_RENDERING_PIPELINE)
    set(SELF_RENDERING_LIB_NAMES
        crypto_openssl
        curl_shared
        keels_ohos
        nghttp2_shared
        shared_libz
        ssl_openssl
    )
    set(SELF_RENDERING_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/pipeline/libs/arm64-v8a")
    foreach(libName IN LISTS SELF_RENDERING_LIB_NAMES)
        add_library(${libName} SHARED IMPORTED)
        set_target_properties(${libName} PROPERTIES IMPORTED_LOCATION
            ${SELF_RENDERING_LIB_DIR}/lib${libName}.so)
        target_link_libraries(tn_frontend PRIVATE ${libName})
    endforeach()
endif()

#cmake_minimum_required(VERSION 3.22.1)
#project(tn_frontend)
#set(CMAKE_CXX_STANDARD 20)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)
#
#file(GLOB_RECURSE TN_FRONTEND_SOURCES
#    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
#    ${CMAKE_CURRENT_SOURCE_DIR}/event/*.cpp
#    ${CMAKE_CURRENT_SOURCE_DIR}/image_wrapper/*.cpp
#    ${CMAKE_CURRENT_SOURCE_DIR}/render/*.cpp
#    ${CMAKE_CURRENT_SOURCE_DIR}/task_executor/*.cpp
#    ${CMAKE_CURRENT_SOURCE_DIR}/pipeline/src/*.cpp
#)
#
## 排除不需要的文件
#list(FILTER TN_FRONTEND_SOURCES EXCLUDE REGEX "\.h$")
#
#if(USE_JD_IMAGE)
#    message(STATUS "USE_JD_IMAGE is defined, including jdImage specific sources")
#    list(APPEND TN_FRONTEND_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/image_wrapper/jd_image_wrapper.cpp)
#else()
#    message(STATUS "USE_JD_IMAGE is not defined, using default implementation")
#endif()
#
#list(APPEND TN_FRONTEND_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/image_wrapper/image_loader.cpp)
#
#add_library(tn_frontend STATIC
#    ${TN_FRONTEND_SOURCES}
#)
#
#target_include_directories(tn_frontend PUBLIC
#    ${CMAKE_CURRENT_SOURCE_DIR}
#    ${CMAKE_CURRENT_SOURCE_DIR}/pipeline/include
#    ${CMAKE_CURRENT_SOURCE_DIR}/third-party
#)
#
#if(USE_SELF_RENDERING_PIPELINE)
#    message(STATUS "USE_SELF_RENDERING_PIPELINE is enabled")
#    add_definitions(-DUSE_SELF_RENDERING_PIPELINE)
#    set(SELF_RENDERING_LIB_NAMES
#        crypto_openssl
#        curl_shared
#        keels_ohos
#        nghttp2_shared
#        shared_libz
#        ssl_openssl
#    )
#    set(SELF_RENDERING_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/pipeline/libs/arm64-v8a")
#    foreach(libName IN LISTS SELF_RENDERING_LIB_NAMES)
#        add_library(${libName} SHARED IMPORTED)
#        set_target_properties(${libName} PROPERTIES IMPORTED_LOCATION
#            ${SELF_RENDERING_LIB_DIR}/lib${libName}.so)
#        target_link_libraries(tn_frontend PRIVATE ${libName})
#    endforeach()
#endif()