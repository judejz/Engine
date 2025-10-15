#ifndef CJMP_RENDER_H
#define CJMP_RENDER_H

#include <ace/xcomponent/native_interface_xcomponent.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 启动 Keels 自渲染管线
 * @param component 从 ArkTS 层获取的 OH_NativeXComponent 实例
 */
void CJMP_StartRenderPipeline(OH_NativeXComponent* component);

/**
 * @brief 请求一次帧渲染
 * @param None
 */
void CJMP_RequestFrame();

/**
 * @brief 挂载TN根结点
 * @param id 从TN侧创建的树的根节点
 */
void CJMP_MountRoot(size_t id);
#ifdef __cplusplus
}
#endif

#endif // CJMP_RENDER_H