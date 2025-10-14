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

#ifdef __cplusplus
}
#endif

#endif // CJMP_RENDER_H