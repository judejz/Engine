#include <memory>
#include "flutter/lib/gestures/team.h"
#include "flutter/lib/gestures/gesture_binding.h"

namespace keels {

// CombiningGestureArenaMember implementation
void CombiningGestureArenaMember::acceptGesture(int pointer) {
    assert(_pointer == pointer);
    assert(_winner != nullptr || !_members.empty());
    close();
    if (!_winner) {
        _winner = _owner->captain ? _owner->captain : _members[0];
    }
    for (auto& member : _members) {
        if (member != _winner) {
            member->rejectGesture(pointer);
        }
    }
    _winner->acceptGesture(pointer);
}

void CombiningGestureArenaMember::rejectGesture(int pointer) {
    assert(_pointer == pointer);
    close();
    for (auto& member : _members) {
        member->rejectGesture(pointer);
    }
}

void CombiningGestureArenaMember::close() {
    assert(!_resolved);
    _resolved = true;
    auto combiner = _owner->removeCombiner(_pointer);
    assert(combiner.get() == this);
}

std::shared_ptr<CombiningGestureArenaEntry> CombiningGestureArenaMember::add(int pointer, std::shared_ptr<GestureArenaMember> member) {
    assert(!_resolved);
    assert(_pointer == pointer);
    _members.push_back(member);
    if (!_entry) {
        _entry = GestureBinding::getInstance().gestureArena.add(pointer, this);
    }
    auto entry = std::make_shared<CombiningGestureArenaEntry>(shared_from_this(), member);
    return entry;
}

void CombiningGestureArenaMember::resolve(std::shared_ptr<GestureArenaMember> member, GestureDisposition disposition) {
    if (_resolved) {
        return;
    }
    switch (disposition) {
        case GestureDisposition::accepted:
            if (!_winner) {
                _winner = _owner->captain ? _owner->captain : member;
            }
            assert(_entry);
            _entry->resolve(disposition);
            break;
        case GestureDisposition::rejected:
            for (auto it = _members.begin(); it != _members.end(); ++it) {
                if (*it == member) {
                    _members.erase(it);
                    break;
                }
            }
            member->rejectGesture(_pointer);
            if (_members.empty()) {
                assert(_entry);
                _entry->resolve(disposition);
            }
    }
}

// CombiningGestureArenaEntry implementation
void CombiningGestureArenaEntry::resolve(GestureDisposition disposition) {
    _combiner->resolve(_member, disposition);
}

// GestureArenaTeam implementation
std::shared_ptr<GestureArenaEntry> GestureArenaTeam::add(int pointer, std::shared_ptr<GestureArenaMember> member) {
    auto& combiner = _combiners[pointer];
    if (!combiner) {
        combiner = std::make_shared<CombiningGestureArenaMember>(shared_from_this(), pointer);
    }
    auto entry = combiner->add(pointer, member);
    return entry;
}

std::shared_ptr<CombiningGestureArenaMember> GestureArenaTeam::removeCombiner(int pointer) {
    auto it = _combiners.find(pointer);
    if (it != _combiners.end()) {
        auto combiner = it->second;
        _combiners.erase(it);
        return combiner;
    }
    return nullptr;
}
}  // namespace keels