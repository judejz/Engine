#include "list_node.h"

#include <iterator>

#include "api/native_node_api.h"
#include "general/types.h"
#include "render/list_item_node.h"
#include "render_node_register.h"
#include "task_executor/task_utils.h"
#include "third_party/nlohmann/json.hpp"

namespace OHOS::Ace::Framework::TNFrontend {

ListNode::ListNode(NodeID id) : RenderNode(id, NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_LIST)) {}

NodeKind ListNode::GetKind() const
{
    return NodeKind::LIST;
}

ListNode::~ListNode() {}

void ListNode::UpdateLayout(const Layout& layout)
{
    if (memcmp(&GetLayout(), &layout, sizeof(Layout)) == 0) {
        // [TODO] log info, same layout
        return;
    }
    RenderNode::UpdateLayout(layout);
    SetNativePadding();
}

void ListNode::RegisterScrollEventsForDefault()
{
    auto weakSelf = weak_from_this();
    Register(GetNodeHandle(), EventKind::ON_LIST_DID_SCROLL, INNER_EVENT_ID_ON_LIST_DID_SCROLL,
        [weakSelf](const std::string& params) {
            if (params == "") {
                return;
            }
            auto node = weakSelf.lock();
            if (!node) {
                return;
            }
            auto listNode = std::static_pointer_cast<ListNode>(node);
            nlohmann::json jsonParams = nlohmann::json::parse(params);
            if (listNode->attrs_.orientation == ListOrientation::VERTICAL) {
                float scrollY = jsonParams["scrollY"];
                if (scrollY > 0) {
                    listNode->LoadMore();
                }
                float offsetY = jsonParams["offsetY"];
                if (offsetY != 0) {
                    listNode->isReachStart_ = false;
                    listNode->isReachEnd_ = false;
                }
            } else {
                float scrollX = jsonParams["scrollX"];
                if (scrollX > 0) {
                    listNode->LoadMore();
                }
                float offsetX = jsonParams["offsetX"];
                if (offsetX != 0) {
                    listNode->isReachStart_ = false;
                    listNode->isReachEnd_ = false;
                }
            }
        });
}

void ListNode::RegisterScrollEventsForPaging()
{
    auto weakSelf = weak_from_this();
    Register(GetNodeHandle(), EventKind::ON_LIST_DID_SCROLL, INNER_EVENT_ID_ON_LIST_DID_SCROLL_FOR_PAGING_ENABLE,
        [weakSelf](const std::string& params) {
            if (params == "") {
                return;
            }
            auto node = weakSelf.lock();
            if (!node) {
                return;
            }
            auto listNode = std::static_pointer_cast<ListNode>(node);

            nlohmann::json jsonParams = nlohmann::json::parse(params);
            if (listNode->attrs_.orientation == ListOrientation::VERTICAL) {
                float offsetY = jsonParams["offsetY"];
                if (offsetY != 0) {
                    listNode->isReachStart_ = false;
                    listNode->isReachEnd_ = false;
                }
            } else {
                float offsetX = jsonParams["offsetX"];
                if (offsetX != 0) {
                    listNode->isReachStart_ = false;
                    listNode->isReachEnd_ = false;
                }
            }
            size_t state = jsonParams["state"];

            if (state == listNode->scrollState_) {
                return;
            }
            if (state == static_cast<int>(KEELS_ARKUI_SCROLL_STATE_SCROLL) ||
                listNode->scrollState_ != static_cast<int>(KEELS_ARKUI_SCROLL_STATE_SCROLL)) {
                listNode->scrollState_ = state;
                return;
            }
            listNode->scrollState_ = state;

            if (state == static_cast<int>(KEELS_ARKUI_SCROLL_STATE_FLING)) {
                float delta = listNode->attrs_.orientation == ListOrientation::VERTICAL ? jsonParams["offsetY"]
                                                                                        : jsonParams["offsetX"];
                if (delta < -10) {
                    listNode->ScrollToPosition(listNode->firstVisibleIndex_, 1);
                    return;
                } else if (delta > 10) {
                    listNode->ScrollToPosition(listNode->firstVisibleIndex_ + listNode->attrs_.spanCount, 1);
                    return;
                }
            }

            Keels_ArkUI_IntOffset listOffset;
            Keels_ArkUI_NodeUtils_GetPositionWithTranslateInScreen(listNode->GetNodeHandle(), &listOffset);

            float middle;
            float parentStart;
            if (listNode->attrs_.orientation == ListOrientation::VERTICAL) {
                auto height = listNode->GetLayout().height;
                middle = Utils::VPToPX(height) / 2 + listOffset.y;
                parentStart = listOffset.y;
            } else {
                auto width = listNode->GetLayout().width;
                middle = Utils::VPToPX(width) / 2 + listOffset.x;
                parentStart = listOffset.x;
            }

            size_t index = listNode->firstVisibleIndex_;
            auto& children = listNode->GetChildren();
            if (children.empty()) {
                return;
            }
            size_t targetIndex = index % children.size();
            auto it = children.begin();
            std::advance(it, targetIndex);
            if (it == children.end()) {
                return;
            }
            if (!(*it)->GetChildren().empty()) {
                auto child = *((*it)->GetChildren().begin());
                Keels_ArkUI_IntOffset childOffset;
                Keels_ArkUI_NodeUtils_GetPositionWithTranslateInScreen(child->GetNodeHandle(), &childOffset);
                int childPositionStart =
                    listNode->attrs_.orientation == ListOrientation::VERTICAL ? childOffset.y : childOffset.x;
                int childPositionMiddle;
                if (listNode->attrs_.orientation == ListOrientation::VERTICAL) {
                    auto height = child->GetLayout().height;
                    childPositionMiddle = childOffset.y + Utils::VPToPX(height) / 2;
                } else {
                    auto width = child->GetLayout().width;
                    childPositionMiddle = childOffset.x + Utils::VPToPX(width) / 2;
                }
                if (childPositionStart > middle) {
                    listNode->ScrollToPosition(index - 1, 1);
                    return;
                }
                if (childPositionMiddle > parentStart) {
                    listNode->ScrollToPosition(index, 1);
                } else {
                    listNode->ScrollToPosition(index + listNode->attrs_.spanCount, 1);
                }
            }
        });
}

void ListNode::RegisterScrollStartEvent()
{
    auto weakSelf = weak_from_this();
    Register(GetNodeHandle(), EventKind::ON_SCROLL_START, INNER_EVENT_ID_ON_LIST_SCROLL_START,
        [weakSelf](const std::string& params) {
            if (params == "") {
                return;
            }
            auto node = weakSelf.lock();
            if (!node) {
                return;
            }
            auto listNode = std::static_pointer_cast<ListNode>(node);
            float maxScroll = 0;
            if (listNode->attrs_.orientation == ListOrientation::VERTICAL) {
                for (auto& listItem : listNode->GetChildren()) {
                    for (auto& child : listItem->GetChildren()) {
                        if (!std::isnan(child->GetLayout().height)) {
                            maxScroll += child->GetLayout().height;
                        }
                    }
                }
                maxScroll -= listNode->GetLayout().height;
            } else {
                for (auto& listItem : listNode->GetChildren()) {
                    for (auto& child : listItem->GetChildren()) {
                        if (!std::isnan(child->GetLayout().width)) {
                            maxScroll += child->GetLayout().width;
                        }
                    }
                }
                maxScroll -= listNode->GetLayout().width;
            }
            listNode->maxScroll_ = maxScroll;
        });
}

void ListNode::RegisterScrollIndexEvent()
{
    auto weakSelf = weak_from_this();
    Register(GetNodeHandle(), EventKind::ON_LIST_SCROLL_INDEX, INNER_EVENT_ID_ON_LIST_SCROLL_INDEX,
        [weakSelf](const std::string& params) {
            if (params == "") {
                return;
            }
            auto node = weakSelf.lock();
            if (!node) {
                return;
            }
            auto listNode = std::static_pointer_cast<ListNode>(node);
            nlohmann::json jsonParams = nlohmann::json::parse(params);
            listNode->firstVisibleIndex_ = jsonParams["firstVisible"];
            listNode->lastVisibleIndex_ = jsonParams["lastVisible"];
            if (listNode->IsReset()) {
                if (listNode->listIndexUpdateCallback_ != nullptr) {
                    (*listNode->listIndexUpdateCallback_)(listNode->attrs_.refId, listNode->firstVisibleIndex_, 0);
                }
            }
            listNode->LoadMore();
        });
}

void ListNode::RegisterOverScrollEvents()
{
    auto weakSelf = weak_from_this();
    Register(GetNodeHandle(), EventKind::ON_REACH_START, INNER_EVENT_ID_ON_LIST_REACH_START,
        [weakSelf](const std::string& params) {
            if (params == "") {
                return;
            }
            auto node = weakSelf.lock();
            if (!node) {
                return;
            }
            auto listNode = std::static_pointer_cast<ListNode>(node);
            listNode->isReachStart_ = true;
        });

    Register(GetNodeHandle(), EventKind::ON_REACH_END, INNER_EVENT_ID_ON_LIST_REACH_END,
        [weakSelf](const std::string& params) {
            if (params == "") {
                return;
            }
            auto node = weakSelf.lock();
            if (!node) {
                return;
            }
            auto listNode = std::static_pointer_cast<ListNode>(node);
            listNode->isReachEnd_ = true;
        });

    Register(GetNodeHandle(), EventKind::ON_TOUCH, INNER_EVENT_ID_ON_LIST_TOUCH, [weakSelf](const std::string& params) {
        if (params == "") {
            return;
        }
        auto node = weakSelf.lock();
        if (!node) {
            return;
        }
        auto listNode = std::static_pointer_cast<ListNode>(node);
        nlohmann::json jsonParams = nlohmann::json::parse(params);
        auto actionType = static_cast<GestureEventActionType>(jsonParams["actionType_"]);

        if (actionType == GestureEventActionType::ACCEPT) {
            listNode->lastDownX_ = jsonParams["screenX"];
            listNode->lastDownY_ = jsonParams["screenY"];
            if (listNode->stateChangedCallback_ != nullptr && listNode->UpdateStateIfChanged(1)) {
                nlohmann::json stateParams = nlohmann::json();
                stateParams["state"] = 1;
                (*listNode->stateChangedCallback_)(stateParams.dump());
            }
            return;
        }

        if (actionType == GestureEventActionType::UPDATE) {
            float screenX = jsonParams["screenX"];
            float screenY = jsonParams["screenY"];
            float distanceX = screenX - listNode->lastDownX_;
            float distanceY = screenY - listNode->lastDownY_;
            listNode->lastDownX_ = screenX;
            listNode->lastDownY_ = screenY;

            if (std::abs(listNode->overscrollDistance_) == listNode->maxOverscroll_ &&
                !listNode->isOverScrollCallback_) {
                listNode->isOverScrollCallback_ = true;
                nlohmann::json callbackParams = nlohmann::json();
                if (listNode->attrs_.orientation == ListOrientation::HORIZONTAL) {
                    callbackParams["orientation"] = listNode->isReachStart_ ? "left" : "right";
                } else {
                    callbackParams["orientation"] = listNode->isReachStart_ ? "top" : "bottom";
                }
                if (listNode->overScrollCallback_ != nullptr) {
                    (*listNode->overScrollCallback_)(callbackParams.dump());
                }
            }

            bool needOverscroll = false;
            float distance = (listNode->attrs_.orientation == ListOrientation::HORIZONTAL) ? distanceX : distanceY;
            needOverscroll =
                (listNode->isReachStart_ && distance > 0) || (distance < 0 && listNode->overscrollDistance_ > 0) ||
                (listNode->isReachEnd_ && distance < 0) || (distance > 0 && listNode->overscrollDistance_ < 0);

            if (needOverscroll) {
                if (listNode->attrs_.orientation == ListOrientation::HORIZONTAL) {
                    listNode->overscrollDistance_ += distanceX * listNode->bounceBackSpeed_;
                    if (listNode->overscrollDistance_ > listNode->maxOverscroll_) {
                        listNode->overscrollDistance_ = listNode->maxOverscroll_;
                    } else if (listNode->overscrollDistance_ < -listNode->maxOverscroll_) {
                        listNode->overscrollDistance_ = -listNode->maxOverscroll_;
                    }
                    listNode->SetTranslate(Utils::PXToVP(listNode->overscrollDistance_), 0, 0);
                } else {
                    listNode->overscrollDistance_ += distanceY * listNode->bounceBackSpeed_;
                    if (listNode->overscrollDistance_ > listNode->maxOverscroll_) {
                        listNode->overscrollDistance_ = listNode->maxOverscroll_;
                    } else if (listNode->overscrollDistance_ < -listNode->maxOverscroll_) {
                        listNode->overscrollDistance_ = -listNode->maxOverscroll_;
                    }
                    listNode->SetTranslate(0, Utils::PXToVP(listNode->overscrollDistance_), 0);
                }
                if (listNode->overScrollOffsetChangedCallback_ != nullptr &&
                    listNode->overscrollDistance_ != listNode->lastOverscrollDistance_) {
                    nlohmann::json offsetParams = nlohmann::json();
                    offsetParams["offset"] = Utils::PXToVP(listNode->overscrollDistance_);
                    (*listNode->overScrollOffsetChangedCallback_)(offsetParams.dump());
                    listNode->lastOverscrollDistance_ = listNode->overscrollDistance_;
                }
            }
            return;
        }

        if (actionType == GestureEventActionType::END || actionType == GestureEventActionType::CANCEL) {
            listNode->lastDownX_ = 0;
            listNode->lastDownY_ = 0;
            listNode->overscrollDistance_ = 0;
            listNode->lastOverscrollDistance_ = 0;
            listNode->isOverScrollCallback_ = false;
            if (listNode->stateChangedCallback_ != nullptr && listNode->UpdateStateIfChanged(0)) {
                nlohmann::json stateParams = nlohmann::json();
                stateParams["state"] = 0;
                (*listNode->stateChangedCallback_)(stateParams.dump());
            }
            if (listNode->overScrollOffsetChangedCallback_ != nullptr) {
                nlohmann::json offsetParams = nlohmann::json();
                offsetParams["offset"] = 0;
                (*listNode->overScrollOffsetChangedCallback_)(offsetParams.dump());
            }
            listNode->SetTranslate(0, 0, 0);
        }
    });
}

void ListNode::LoadMore()
{
    if (!loadMoreEnable_) {
        return;
    }
    int childCount = static_cast<int>(GetChildren().size());
    if (lastVisibleIndex_ >= childCount - 2 && childCount < GetDataSize()) {
        loadMoreEnable_ = false;
        if (listLoadMoreCallback_ != nullptr) {
            (*listLoadMoreCallback_)(GetBuildId(), GetBufferSize());
        }
        auto weakThis = weak_from_this();
        auto task = [weakThis] {
            auto node = weakThis.lock();
            auto sharedListNode = std::static_pointer_cast<ListNode>(node);
            if (sharedListNode) {
                sharedListNode->loadMoreEnable_ = true;
            }
        };
        TaskUtils::MainThreadRunAsyncTask(std::move(task));
    }
}

void ListNode::SetListAttributes(const ListAttributes& attrs, bool isFirstSet)
{
    SetCommonAttributes(attrs, attrs_, isFirstSet);
    if (!adapter_) {
        adapter_ = std::make_unique<ListNodeAdapter>(std::static_pointer_cast<ListNode>(shared_from_this()));
        adapter_->Initialize();
    }

    // default attributes
    if (isFirstSet) {
        auto scrollBarDisplayItem = Utils::GetAttributeItemByNumberValue(KEELS_ARKUI_SCROLL_BAR_DISPLAY_MODE_OFF);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_BAR_DISPLAY_MODE, &scrollBarDisplayItem);
        auto edgeEffectItem = Utils::GetAttributeItemByNumberValue(KEELS_ARKUI_EDGE_EFFECT_NONE);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_EDGE_EFFECT, &edgeEffectItem);
        auto frictionItem = Utils::GetAttributeItemByNumberValue(LIST_DEFAULT_FRICTION);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_FRICTION, &frictionItem);
        RegisterScrollStartEvent();
        RegisterScrollIndexEvent();
    }
    if (isFirstSet || attrs_.orientation != attrs.orientation) {
        Keels_ArkUI_Axis axis = (attrs.orientation == ListOrientation::HORIZONTAL) ? KEELS_ARKUI_AXIS_HORIZONTAL
                                                                                   : KEELS_ARKUI_AXIS_VERTICAL;
        auto directionItem = Utils::GetAttributeItemByNumberValue(axis);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_LIST_DIRECTION, &directionItem);
    }
    if (isFirstSet || attrs_.spanCount != attrs.spanCount) {
        auto lanesItem = Utils::GetAttributeItemByNumberValue(attrs.spanCount);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_LIST_LANES, &lanesItem);
    }
    if (isFirstSet || attrs_.space != attrs.space) {
        auto spaceItem = Utils::GetAttributeItemByNumberValue(attrs.space);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_LIST_SPACE, &spaceItem);
    }
    if (isFirstSet || attrs_.scrollEnable != attrs.scrollEnable) {
        auto scrollEnableItem = Utils::GetAttributeItemByNumberValue(attrs.scrollEnable);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_ENABLE_SCROLL_INTERACTION, &scrollEnableItem);
    }
    if (isFirstSet || attrs_.maxOverScroll != attrs.maxOverScroll) {
        maxOverscroll_ = Utils::VPToPX(attrs.maxOverScroll);
    }
    if (isFirstSet || attrs_.circular != attrs.circular) {
        if (attrs.circular) {
            SetCacheCount(0);
        }
        HandleCircularAttribute(attrs.circular);
    }
    if (isFirstSet || attrs_.autoPlay != attrs.autoPlay) {
        CheckAutoPlay(isFirstSet, attrs);
    }
    if (isFirstSet || attrs.pagingEnable != attrs_.pagingEnable) {
        if (attrs.pagingEnable) {
            Unregister(GetNodeHandle(), EventKind::ON_LIST_DID_SCROLL, INNER_EVENT_ID_ON_LIST_DID_SCROLL);
            RegisterScrollEventsForPaging();
        } else {
            Unregister(
                GetNodeHandle(), EventKind::ON_LIST_DID_SCROLL, INNER_EVENT_ID_ON_LIST_DID_SCROLL_FOR_PAGING_ENABLE);
            RegisterScrollEventsForDefault();
        }
    }
    if ((isFirstSet && attrs.overScrollEnable) || attrs.overScrollEnable != attrs_.overScrollEnable) {
        if (attrs.overScrollEnable) {
            RegisterOverScrollEvents();
        } else {
            Unregister(GetNodeHandle(), EventKind::ON_REACH_START, INNER_EVENT_ID_ON_LIST_REACH_START);
            Unregister(GetNodeHandle(), EventKind::ON_REACH_END, INNER_EVENT_ID_ON_LIST_REACH_END);
            Unregister(GetNodeHandle(), EventKind::ON_TOUCH, INNER_EVENT_ID_ON_LIST_TOUCH);
        }
    }
    attrs_ = attrs;
}

ListOrientation ListNode::GetOrientation() const
{
    return attrs_.orientation;
}

void ListNode::AddChild(const std::shared_ptr<RenderNode>& child)
{
    if (!child) {
        // [TODO] warn log
        return;
    }
    NodeID listItemId = RenderNodeRegister::GetNextReservedId();
    auto listItemNode = RenderNodeRegister::Create(listItemId, NodeKind::LIST_ITEM);
    listItemNode->AddChild(child);
    RenderNode::AddChild(listItemNode);
    adapter_->AddChildId(listItemId);
    if (!attrs_.circular) {
        adapter_->UpdateTotalCount();
    }
}

void ListNode::AddChildAtIndex(const std::shared_ptr<RenderNode>& child, const size_t index)
{
    if (!child) {
        // [TODO] warn log
        return;
    }

    auto listItemId = child->GetID();
    auto insertNode = child;
    if (child->GetKind() != NodeKind::LIST_ITEM) {
        listItemId = RenderNodeRegister::GetNextReservedId();
        auto listItemNode = RenderNodeRegister::Create(listItemId, NodeKind::LIST_ITEM);
        listItemNode->AddChild(child);
        insertNode = listItemNode;
    }

    RenderNode::AddChildAtIndex(insertNode, index);
    adapter_->InsertChildIdAt(index, listItemId);
    if (!attrs_.circular) {
        adapter_->UpdateTotalCount();
    }
}

void ListNode::RemoveChild(const std::shared_ptr<RenderNode>& child)
{
    if (!child) {
        // [TODO] warn log
        return;
    }
    auto& children = GetMutableChildren();
    auto it = std::find(children.begin(), children.end(), child);
    if (it != children.end()) {
        size_t removeIndex = std::distance(children.begin(), it);
        NativeNodeApi::RemoveChild(GetNodeHandle(), child->GetNodeHandle());
        child->SetParent(nullptr);
        children.erase(it);
        adapter_->RemoveChildIdAt(removeIndex);
        if (!attrs_.circular) {
            adapter_->UpdateTotalCount();
        }
    }
}

void ListNode::RemoveChildAtIndexes(const std::vector<size_t>& indexes)
{
    if (indexes.empty()) {
        // [TODO] warn log
        return;
    }
    RenderNode::RemoveChildAtIndexes(indexes);
    std::vector<NodeID> newChildIds;
    for (const auto& listItemNode : GetChildren()) {
        newChildIds.push_back(listItemNode->GetID());
    }
    adapter_->SetChildIds(newChildIds);
    if (!attrs_.circular) {
        adapter_->UpdateTotalCount();
    }
}

void ListNode::SetScrollInitialIndex(uint32_t index)
{
    auto scrollToIndex = Utils::GetAttributeItemByNumberValue(index);
    NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_LIST_INITIAL_INDEX, &scrollToIndex);
}

void ListNode::ScrollToPosition(uint32_t index, int flag)
{
    auto scrollToIndexItem = Utils::GetAttributeItemByNumberValue(index, flag);
    NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_LIST_SCROLL_TO_INDEX, &scrollToIndexItem);
}

void ListNode::SetCacheCount(int32_t count)
{
    auto cacheItem = Utils::GetAttributeItemByNumberValue(count);
    NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_LIST_CACHED_COUNT, &cacheItem);
}

void ListNode::HandleCircularAttribute(bool isCircular)
{
    if (isCircular) {
        SetScrollInitialIndex(0);
        adapter_->UpdateTotalCount(true);
        ScrollToPosition(0, 0);
    } else {
        adapter_->UpdateTotalCount(false);
        SetScrollInitialIndex(0);
        ScrollToPosition(0, 0);
    }
}

void ListNode::SetScrollToIndexOffset(uint32_t index, int flag, int alignment, uint32_t offset)
{
    auto scrollToIndexItem = Utils::GetAttributeItemByNumberValue(index, flag, alignment, offset);
    NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_LIST_SCROLL_TO_INDEX, &scrollToIndexItem);
}

void ListNode::SetTranslate(float x, float y, float z)
{
    auto translateItem = Utils::GetAttributeItemByNumberValue(x, y, z);
    NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TRANSLATE, &translateItem);
}

void ListNode::UpdatePropsEnd(int position, int offset)
{
    if (attrs_.isReset) {
        if (lastVisibleIndex_ != -1 && position > lastVisibleIndex_) {
            SetScrollToIndexOffset(lastVisibleIndex_, 0, KEELS_ARKUI_SCROLL_ALIGNMENT_START, offset);
        } else {
            SetScrollToIndexOffset(position, 0, KEELS_ARKUI_SCROLL_ALIGNMENT_START, offset);
        }
    }
}

void ListNode::CheckAutoPlay(bool isFirstSet, const ListAttributes& attrs)
{
    if (!attrs.autoPlay) {
        if (!isFirstSet) {
            Unregister(
                GetNodeHandle(), EventKind::ON_LIST_SCROLL_INDEX, INNER_EVENT_ID_ON_LIST_SCROLL_INDEX_FOR_AUTO_PLAY);
            Unregister(GetNodeHandle(), EventKind::ON_SCROLL_START, INNER_EVENT_ID_ON_LIST_SCROLL_START_FOR_AUTO_PLAY);
            Unregister(GetNodeHandle(), EventKind::ON_SCROLL_END, INNER_EVENT_ID_ON_LIST_SCROLL_END_FOR_AUTO_PLAY);
            uiTimer_ = nullptr;
        }
        return;
    }
    std::weak_ptr<ListNode> weakSelf = std::static_pointer_cast<ListNode>(shared_from_this());
    Register(GetNodeHandle(), EventKind::ON_LIST_SCROLL_INDEX, INNER_EVENT_ID_ON_LIST_SCROLL_INDEX_FOR_AUTO_PLAY,
        [weakSelf](const std::string& params) {
            if (auto listNode = weakSelf.lock()) {
                nlohmann::json parsed = nlohmann::json::parse(params);
                listNode->globalIndex_ = parsed["firstVisible"];
            }
        });
    Register(GetNodeHandle(), EventKind::ON_SCROLL_START, INNER_EVENT_ID_ON_LIST_SCROLL_START_FOR_AUTO_PLAY,
        [weakSelf](const std::string& params) {
            if (auto listNode = weakSelf.lock()) {
                listNode->isScrolling_ = true;
            }
        });
    Register(GetNodeHandle(), EventKind::ON_SCROLL_END, INNER_EVENT_ID_ON_LIST_SCROLL_END_FOR_AUTO_PLAY,
        [weakSelf](const std::string& params) {
            if (auto listNode = weakSelf.lock()) {
                listNode->isScrolling_ = false;
            }
        });
    if (uiTimer_) {
        if (uiTimer_->GetTime() == attrs.interval) {
            return;
        }
        uiTimer_ = nullptr;
    }
    IntervalAutoPlay(attrs, attrs.interval);
}

void ListNode::IntervalAutoPlay(const ListAttributes& attrs, uint32_t intervalTime)
{
    auto listNode = std::static_pointer_cast<ListNode>(shared_from_this());
    uiTimer_ = std::make_shared<UITimer>();
    uiTimer_->TimerStart(NapiEnvironment::GetEnv(), listNode.get(), intervalTime, static_cast<int>(attrs.orientation),
        [](void* userdata) {
            auto listNode = reinterpret_cast<ListNode*>(userdata);
            if (listNode->isScrolling_) {
                return;
            }
            listNode->ScrollToPosition(listNode->globalIndex_ + 1);
        });
}

bool ListNode::IsReset() const
{
    return attrs_.isReset;
}

int ListNode::GetDataSize() const
{
    return attrs_.dataSize;
}

int ListNode::GetBuildId() const
{
    return attrs_.buildId;
}

int ListNode::GetBufferSize() const
{
    return attrs_.loadBufferSize;
}

float ListNode::CalculateVisibleRatio(int32_t visibleIndex) const
{
    if (visibleIndex < 0) {
        return 0.0f;
    }
    const auto& children = GetChildren();
    if (children.empty()) {
        return 0.0f;
    }
    size_t realIndex = static_cast<size_t>(visibleIndex) % children.size();
    auto it = children.begin();
    std::advance(it, realIndex);
    if (it == children.end()) {
        return 0.0f;
    }
    auto listItem = *it;
    if (!listItem || listItem->GetChildren().empty()) {
        return 0.0f;
    }
    auto child = *listItem->GetChildren().begin();
    if (!child) {
        return 0.0f;
    }
    Keels_ArkUI_IntOffset itemOffset;
    Keels_ArkUI_NodeUtils_GetPositionWithTranslateInScreen(listItem->GetNodeHandle(), &itemOffset);
    Keels_ArkUI_IntOffset listOffset;
    Keels_ArkUI_NodeUtils_GetPositionWithTranslateInScreen(GetNodeHandle(), &listOffset);
    float itemWidth = Utils::VPToPX(child->GetLayout().width);
    float itemHeight = Utils::VPToPX(child->GetLayout().height);
    float parentWidth = Utils::VPToPX(GetLayout().width);
    float parentHeight = Utils::VPToPX(GetLayout().height);
    if (!std::isfinite(itemWidth) || !std::isfinite(itemHeight) || !std::isfinite(parentWidth) ||
        !std::isfinite(parentHeight) || itemWidth <= 0.0f || itemHeight <= 0.0f || parentWidth <= 0.0f ||
        parentHeight <= 0.0f) {
        return 0.0f;
    }
    auto clamp01 = [](float v) -> float { return std::min(1.0f, std::max(0.0f, v)); };
    float itemLeft = static_cast<float>(itemOffset.x - listOffset.x);
    float itemTop = static_cast<float>(itemOffset.y - listOffset.y);
    if (GetOrientation() == ListOrientation::HORIZONTAL) {
        int spanCount = attrs_.spanCount;
        if (spanCount > 1) {
            itemHeight /= static_cast<float>(spanCount);
        }
        float visibleLeft = std::max(itemLeft, 0.0f);
        float visibleTop = std::max(itemTop, 0.0f);
        float visibleRight = std::min(itemLeft + itemWidth, parentWidth);
        float visibleBottom = std::min(itemTop + itemHeight, parentHeight);
        float visibleWidth = std::max(0.0f, visibleRight - visibleLeft);
        float visibleHeight = std::max(0.0f, visibleBottom - visibleTop);
        float totalArea = itemWidth * itemHeight;
        if (totalArea <= 0.0f) {
            return 0.0f;
        }
        return clamp01((visibleWidth * visibleHeight) / totalArea);
    }
    float visibleTop = std::max(itemTop, 0.0f);
    float visibleBottom = std::min(itemTop + itemHeight, parentHeight);
    float visibleHeight = std::max(0.0f, visibleBottom - visibleTop);
    return clamp01(visibleHeight / itemHeight);
}

std::string ListNode::GetRefId()
{
    return attrs_.refId;
}

float ListNode::GetMaxScroll() const
{
    return maxScroll_;
}

void ListNode::SetOverScrollCallback(std::shared_ptr<std::function<void(const std::string&)>> callback)
{
    overScrollCallback_ = callback;
}

void ListNode::SetOverScrollOffsetChangedCallback(std::shared_ptr<std::function<void(const std::string&)>> callback)
{
    overScrollOffsetChangedCallback_ = callback;
}

void ListNode::SetStateChangedCallback(std::shared_ptr<std::function<void(const std::string&)>> callback)
{
    stateChangedCallback_ = callback;
}

void ListNode::SetListIndexUpdateCallback(std::shared_ptr<std::function<void(std::string&, int, int)>> callback)
{
    listIndexUpdateCallback_ = callback;
}

void ListNode::SetListLoadMoreCallback(std::shared_ptr<std::function<void(int, int)>> callback)
{
    listLoadMoreCallback_ = callback;
}

int32_t ListNode::GetFirstVisibleIndex() const
{
    return firstVisibleIndex_;
}

int32_t ListNode::GetLastVisibleIndex() const
{
    return lastVisibleIndex_;
}

bool ListNode::UpdateStateIfChanged(int32_t state)
{
    if (state == stateChangeState_) {
        return false;
    }
    stateChangeState_ = state;
    return true;
}

} // namespace OHOS::Ace::Framework::TNFrontend