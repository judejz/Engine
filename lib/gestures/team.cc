#include "team.h"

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

std::shared_ptr<GestureArenaEntry> CombiningGestureArenaMember::add(int pointer, std::shared_ptr<GestureArenaMember> member) {
    assert(!_resolved);
    assert(_pointer == pointer);
    _members.push_back(member);
    if (!_entry) {
        // _entry = GestureBinding::instance().gestureArena.add(pointer, this);
    }
    auto thisShared = std::make_shared<CombiningGestureArenaMember>(*this);
    return std::make_shared<CombiningGestureArenaEntry>(thisShared, _members.back());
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
            _entry->resolve(disposition);
            break;
        case GestureDisposition::rejected:
            member->rejectGesture(_pointer);
            if (_members.empty()) {
                _entry->resolve(disposition);
            }
            _members.erase(std::remove_if(_members.begin(), _members.end(),
                [member](const std::shared_ptr<GestureArenaMember>& m) {
                    return m == member;
                }), _members.end());
            break;
    }
}

// CombiningGestureArenaEntry implementation
void CombiningGestureArenaEntry::resolve(GestureDisposition disposition) {
    _combiner->resolve(_member, disposition);
}

// GestureArenaTeam implementation
std::shared_ptr<GestureArenaEntry> GestureArenaTeam::add(int pointer, std::shared_ptr<GestureArenaMember> member) {
    auto& combiner = _combiners[pointer];
    auto thisShared = std::make_shared<GestureArenaTeam>(*this);
    if (!combiner) {
        combiner = std::make_shared<CombiningGestureArenaMember>(thisShared, pointer);
    }
    return combiner->add(pointer, member);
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