#include "team.h"

// CombiningGestureArenaMember implementation
void CombiningGestureArenaMember::acceptGesture(int pointer) {
    assert(_pointer == pointer);
    assert(_winner != nullptr || !_members.empty());
    close();
    if (!_winner) {
        _winner = _owner->captain ? _owner->captain.get() : _members[0].get();
    }
    for (auto& member : _members) {
        if (member.get() != _winner) {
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
    assert(combiner == this);
    if (combiner == this) {}
}

std::shared_ptr<GestureArenaEntry> CombiningGestureArenaMember::add(int pointer, std::shared_ptr<GestureArenaMember> member) {
    assert(!_resolved);
    assert(_pointer == pointer);
    _members.push_back(std::move(member));
    if (!_entry) {
        // _entry = GestureBinding::instance().gestureArena.add(pointer, this);
    }
    return std::make_shared<CombiningGestureArenaEntry>(this, _members.back().get());
}

void CombiningGestureArenaMember::resolve(std::shared_ptr<GestureArenaMember> member, GestureDisposition disposition) {
    if (_resolved) {
        return;
    }
    switch (disposition) {
        case GestureDisposition::accepted:
            if (!_winner) {
                _winner = _owner->captain ? _owner->captain.get() : member.get();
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
                    return m.get() == member;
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
    if (!combiner) {
        combiner = std::make_shared<CombiningGestureArenaMember>(this, pointer);
    }
    return combiner->add(pointer, std::move(member));
}

std::shared_ptr<CombiningGestureArenaMember> GestureArenaTeam::removeCombiner(int pointer) {
    auto it = _combiners.find(pointer);
    if (it != _combiners.end()) {
        auto combiner = it->second.get();
        _combiners.erase(it);
        return combiner;
    }
    return nullptr;
}
