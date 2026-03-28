# External Integration Guide for tn_frontend

This document explains how to move the `tn_frontend` directory to another project and integrate it into TaroNativeHarmonyOS as a source code dependency.

## Step 1: Move tn_frontend to Another Project

1. **Copy the tn_frontend directory** to your external project:
   ```bash
   cp -r /path/to/TaroNativeHarmonyOS/tn_frontend /path/to/external/project/
   ```

2. **Ensure the directory structure** in the external project is maintained:
   ```
   external_project/
   └── tn_frontend/
       ├── src/
       ├── build_config_example.md
       └── register_image_impl_example.md
   ```

## Step 2: Modify TaroNativeHarmonyOS Build Configuration

### 2.1 Update CMakeLists.txt

Edit `/path/to/TaroNativeHarmonyOS/silkTaroNativeLib/src/main/cpp/taro-native/CMakeLists.txt`:

1. **Add a CMake variable** for the external tn_frontend path at the top of the file:
   ```cmake
   # Add this after the project() command
   set(EXTERNAL_TN_FRONTEND_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../../external_project/tn_frontend" CACHE STRING "Path to external tn_frontend directory")
   ```

2. **Update the target_sources section** to use the external path:
   ```cmake
   # Replace the existing tn_frontend sources with this:
   target_sources(JDSilkTaroNativeOH PRIVATE
       tn2cjmp/ref_api.cpp
       tn2cjmp/render_tree_manager.cpp
       tn2cjmp/utils.cpp
       tn2cjmp/window_view_synchronizer.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/device_info.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/font_collector.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/image_info_cache.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/image_utils.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/native_gesture_api.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/native_node_api.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/utils.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/ui_timer.cpp
       # event
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/click_obj.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/event_factory.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/event_receiver.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/gesture_obj.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/image_obj.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/input_obj.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/node_event_handler.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/scroll_obj.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/swiper_obj.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/event/touch_obj.cpp
       # render
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/custom_view_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/image_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/input_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/list_item_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/list_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/list_node_adapter.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/render_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/render_node_register.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/rich_text_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/scroll_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/stack_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/swiper_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/text_base_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/text_node.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/image_wrapper_implementation.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/image_wrapper_factory.cpp
       # task_executor
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/task_executor/napi_task_runner.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/task_executor/task_executor.cpp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/task_executor/task_utils.cpp
   )
   ```

3. **Update the target_include_directories section** to use the external path:
   ```cmake
   # Replace the existing tn_frontend includes with this:
   target_include_directories(JDSilkTaroNativeOH PUBLIC
       tn2cjmp
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend
       ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/pipeline/include
   )
   ```

4. **Update the pipeline source paths** if needed:
   ```cmake
   if(NOT USE_SELF_RENDERING_PIPELINE)
       message(STATUS "USE_SELF_RENDERING_PIPELINE is disabled")
       target_sources(JDSilkTaroNativeOH PRIVATE
           ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/pipeline/src/mock_pipeline_start_api.cpp
           ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/pipeline/src/mock_window_view_api.cpp
       )
   else()
       # ... existing code ...
       set(SELF_RENDERING_LIB_DIR "${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/pipeline/libs/arm64-v8a")
       # ... existing code ...
   endif()
   ```

### 2.2 Update Header Include Paths

Ensure that all header includes in the TaroNativeHarmonyOS codebase use relative paths that work with the external tn_frontend location. Most includes should already be using relative paths, but you may need to adjust some if they're using absolute paths.

## Step 3: Build Configuration

### 3.1 For JD Vendor

When building for JD vendor, ensure the `JD_VENDOR` macro is defined:

```cmake
# In the external project's CMakeLists.txt
add_definitions(-DJD_VENDOR)

# Also add the JD-specific source file
target_sources(JDSilkTaroNativeOH PRIVATE
    ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/render/jd_image_wrapper_implementation.cpp
)
```

### 3.2 For Other Vendors

No special configuration is needed for other vendors. The build system will automatically use the default implementation.

## Step 4: Verify the Integration

1. **Clean the build**:
   ```bash
   cd /path/to/TaroNativeHarmonyOS
   rm -rf .cxx
   ```

2. **Build the project**:
   ```bash
   cd /path/to/TaroNativeHarmonyOS
   ./build.sh
   ```

3. **Run the application** to ensure everything works correctly.

## Benefits of External Integration

- **Separate Development** : The tn_frontend can be developed independently in its own project.
- **Version Control** : The tn_frontend can have its own version control and release cycle.
- **Reusability** : The tn_frontend can be reused across multiple projects.
- **Clearer Boundaries** : The separation makes it clearer which code belongs to which project.

## Troubleshooting

### Common Issues

1. **CMake Errors**:
    - **Issue**: `Could not find file: ${EXTERNAL_TN_FRONTEND_PATH}/src/main/cpp/taro-native/tn_frontend/device_info.cpp`
    - **Solution**: Check that the `EXTERNAL_TN_FRONTEND_PATH` variable is set correctly and that the file exists at the specified path.

2. **Header Include Errors**:
    - **Issue**: `fatal error: 'tn_frontend/render/image_wrapper_interface.h' file not found`
    - **Solution**: Check that the `target_include_directories` section is correctly configured and that the header file exists.

3. **Linker Errors**:
    - **Issue**: `undefined reference to OHOS::Ace::Framework::TNFrontend::ImageWrapperFactory::CreateImageWrapper()`
    - **Solution**: Check that all required source files are included in the `target_sources` section.

### Debugging Tips

- **Enable CMake Verbose Output**:
  ```bash
  cmake -DCMAKE_VERBOSE_MAKEFILE=ON .
  ```

- **Check the Generated Makefiles**:
  Look at the generated Makefiles to see if the paths are correctly resolved.

- **Verify File Existence**:
  Use `ls` to verify that all files exist at the specified paths.

## Conclusion

By following these steps, you can successfully move the tn_frontend directory to another project and integrate it into TaroNativeHarmonyOS as a source code dependency. This approach provides greater flexibility and separation of concerns between projects.
