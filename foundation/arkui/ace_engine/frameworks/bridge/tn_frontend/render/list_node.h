#ifndef TNFRONTEND_RENDER_LISTNODE_H
#define TNFRONTEND_RENDER_LISTNODE_H

#include "general/types.h"
#include "list_node_adapter.h"
#include "render_node.h"
#include "timer/ui_timer.h"

namespace OHOS::Ace::Framework::TNFrontend {
enum class ListOrientation : uint8_t {
    VERTICAL = 0,
    HORIZONTAL = 1,
};

struct ListAttributes : public CommonAttributes {
    bool scrollEnable = true;
    bool circular = false;
    bool autoPlay = false;
    bool isReset = false;
    bool pagingEnable = false;
    bool overScrollEnable = false;
    ListOrientation orientation = ListOrientation::HORIZONTAL;
    int32_t spanCount = LIST_DEFAULT_SPAN_COUNT;
    float space = LIST_DEFAULT_SPACE;
    float maxOverScroll = LIST_MAX_OVERSCROLL;
    int buildId = -1;
    int dataSize = 0;
    int loadBufferSize = 0;
    std::string refId = "";
    uint32_t interval = LIST_DEFAULT_INTERVAL_TIME;
};

class ListNode : public RenderNode {
public:
    explicit ListNode(NodeID id);
    ~ListNode() override;

    NodeKind GetKind() const override;
    void UpdateLayout(const Layout& layout) override;
    void SetListAttributes(const ListAttributes& attrs, bool isFirstSet);
    ListOrientation GetOrientation() const;
    void AddChild(const std::shared_ptr<RenderNode>& child) override;
    void AddChildAtIndex(const std::shared_ptr<RenderNode>& child, const size_t index) override;
    void RemoveChild(const std::shared_ptr<RenderNode>& child) override;
    void RemoveChildAtIndexes(const std::vector<size_t>& indexes) override;
    void ScrollToPosition(uint32_t index, int flag = 1);
    bool IsReset() const;
    int GetDataSize() const;
    int GetBuildId() const;
    int GetBufferSize() const;
    float CalculateVisibleRatio(int32_t visibleIndex) const;
    std::string GetRefId();
    float GetMaxScroll() const;
    void UpdatePropsEnd(int position, int offset);
    void SetListIndexUpdateCallback(std::shared_ptr<std::function<void(std::string&, int, int)>> callback);
    void SetListLoadMoreCallback(std::shared_ptr<std::function<void(int, int)>> callback);
    void SetOverScrollCallback(std::shared_ptr<std::function<void(const std::string&)>> callback);
    void SetOverScrollOffsetChangedCallback(std::shared_ptr<std::function<void(const std::string&)>> callback);
    void SetStateChangedCallback(std::shared_ptr<std::function<void(const std::string&)>> callback);
    int32_t GetFirstVisibleIndex() const;
    int32_t GetLastVisibleIndex() const;
    bool UpdateStateIfChanged(int32_t state);
    void LoadMore();

private:
    void RegisterScrollEventsForPaging();
    void RegisterScrollEventsForDefault();
    void RegisterScrollStartEvent();
    void RegisterScrollIndexEvent();
    void RegisterOverScrollEvents();

    void HandleCircularAttribute(bool isCircular);
    void SetScrollInitialIndex(uint32_t index);
    void SetScrollToIndexOffset(uint32_t index, int flag, int alignment, uint32_t offset);
    void SetTranslate(float x, float y, float z);
    void SetCacheCount(int32_t count);
    void CheckAutoPlay(bool isFirstSet, const ListAttributes& attrs);
    void IntervalAutoPlay(const ListAttributes& attrs, uint32_t intervalTime);

    bool isScrolling_ = false;
    bool isOverScrollCallback_ = false;
    bool isReachStart_ = false;
    bool isReachEnd_ = false;
    bool loadMoreEnable_ = true;
    int32_t globalIndex_;
    int32_t firstVisibleIndex_ = -1;
    int32_t lastVisibleIndex_ = -1;
    int32_t stateChangeState_ = -1;
    int32_t scrollState_ = -1;
    float maxScroll_ = 0;
    float maxOverscroll_ = LIST_MAX_OVERSCROLL;
    float bounceBackSpeed_ = LIST_BOUNCE_BACK_SPEED;
    float overscrollDistance_ = 0;
    float lastOverscrollDistance_ = 0;
    float lastDownX_ = 0;
    float lastDownY_ = 0;

    ListAttributes attrs_;
    std::unique_ptr<ListNodeAdapter> adapter_;
    std::shared_ptr<UITimer> uiTimer_;
    std::shared_ptr<std::function<void(std::string&, int, int)>> listIndexUpdateCallback_ = nullptr;
    std::shared_ptr<std::function<void(int, int)>> listLoadMoreCallback_ = nullptr;
    std::shared_ptr<std::function<void(const std::string&)>> overScrollCallback_ = nullptr;
    std::shared_ptr<std::function<void(const std::string&)>> overScrollOffsetChangedCallback_ = nullptr;
    std::shared_ptr<std::function<void(const std::string&)>> stateChangedCallback_ = nullptr;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_LISTNODE_H
