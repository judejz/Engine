#include "arena.h"

namespace flutter {

// Initialize the debug flag
bool GestureArenaManager::debugPrintGestureArenaDiagnostics = false;

// GestureArenaEntry implementation
GestureArenaEntry::GestureArenaEntry(GestureArenaManager* arena, int pointer, GestureArenaMember* member)
    : _arena(arena), _pointer(pointer), _member(member) {}

void GestureArenaEntry::resolve(GestureDisposition disposition) {
    _arena->_resolve(_pointer, _member, disposition);
}

// _GestureArena implementation
void _GestureArena::add(GestureArenaMember* member) {
    assert(isOpen);
    members.push_back(member);
}

std::string _GestureArena::toString() const {
    std::string buffer;
    if (members.empty()) {
        buffer += "<empty>";
    } else {
        for (const auto& member : members) {
            if (member == eagerWinner) {
                buffer += std::to_string(reinterpret_cast<uintptr_t>(member)) + " (eager winner), ";
            } else {
                buffer += std::to_string(reinterpret_cast<uintptr_t>(member)) + ", ";
            }
        }
        buffer = buffer.substr(0, buffer.length() - 2); // Remove trailing comma and space
    }
    if (isOpen) {
        buffer += " [open]";
    }
    if (isHeld) {
        buffer += " [held]";
    }
    if (hasPendingSweep) {
        buffer += " [hasPendingSweep]";
    }
    return buffer;
}

// GestureArenaManager implementation
std::unique_ptr<GestureArenaEntry> GestureArenaManager::add(int pointer, GestureArenaMember* member) {
    auto& state = _arenas[pointer];
    if (!state) {
        state = std::make_unique<_GestureArena>();
        _debugLogDiagnostic(pointer, "★ Opening new gesture arena.");
    }
    state->add(member);
    _debugLogDiagnostic(pointer, "Adding: " + std::to_string(reinterpret_cast<uintptr_t>(member)));
    return std::make_unique<GestureArenaEntry>(this, pointer, member);
}

void GestureArenaManager::close(int pointer) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena either never existed or has been resolved
    }
    auto& state = it->second;
    state->isOpen = false;
    _debugLogDiagnostic(pointer, "Closing", state.get());
    _tryToResolveArena(pointer, state.get());
}

void GestureArenaManager::sweep(int pointer) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena either never existed or has been resolved
    }
    auto& state = it->second;
    assert(!state->isOpen);
    if (state->isHeld) {
        state->hasPendingSweep = true;
        _debugLogDiagnostic(pointer, "Delaying sweep", state.get());
        return; // Arena is being held for a long-lived member
    }
    _debugLogDiagnostic(pointer, "Sweeping", state.get());
    _arenas.erase(it);
    if (!state->members.empty()) {
        // First member wins
        _debugLogDiagnostic(pointer, "Winner: " + std::to_string(reinterpret_cast<uintptr_t>(state->members.front())));
        state->members.front()->acceptGesture(pointer);
        // Reject all other members
        for (size_t i = 1; i < state->members.size(); ++i) {
            state->members[i]->rejectGesture(pointer);
        }
    }
}

void GestureArenaManager::hold(int pointer) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena either never existed or has been resolved
    }
    auto& state = it->second;
    state->isHeld = true;
    _debugLogDiagnostic(pointer, "Holding", state.get());
}

void GestureArenaManager::release(int pointer) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena either never existed or has been resolved
    }
    auto& state = it->second;
    state->isHeld = false;
    _debugLogDiagnostic(pointer, "Releasing", state.get());
    if (state->hasPendingSweep) {
        sweep(pointer);
    }
}

void GestureArenaManager::_resolve(int pointer, GestureArenaMember* member, GestureDisposition disposition) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena has already resolved
    }
    auto& state = it->second;
    assert(std::find(state->members.begin(), state->members.end(), member) != state->members.end());
    switch (disposition) {
        case GestureDisposition::accepted:
            _debugLogDiagnostic(pointer, "Accepting: " + std::to_string(reinterpret_cast<uintptr_t>(member)));
            if (state->isOpen) {
                if (!state->eagerWinner) {
                    state->eagerWinner = member;
                }
            } else {
                _debugLogDiagnostic(pointer, "Self-declared winner: " + std::to_string(reinterpret_cast<uintptr_t>(member)));
                _resolveInFavorOf(pointer, state.get(), member);
            }
            break;
        case GestureDisposition::rejected:
            _debugLogDiagnostic(pointer, "Rejecting: " + std::to_string(reinterpret_cast<uintptr_t>(member)));
            state->members.erase(std::remove(state->members.begin(), state->members.end(), member), state->members.end());
            member->rejectGesture(pointer);
            if (!state->isOpen) {
                _tryToResolveArena(pointer, state.get());
            }
            break;
    }
}

void GestureArenaManager::_tryToResolveArena(int pointer, _GestureArena* state) {
    assert(_arenas[pointer].get() == state);
    assert(!state->isOpen);
    if (state->members.size() == 1) {
        // Resolve by default if only one member remains
        _resolveByDefault(pointer, state);
    } else if (state->members.empty()) {
        _arenas.erase(pointer);
        _debugLogDiagnostic(pointer, "Arena empty.");
    } else if (state->eagerWinner) {
        _debugLogDiagnostic(pointer, "Eager winner: " + std::to_string(reinterpret_cast<uintptr_t>(state->eagerWinner)));
        _resolveInFavorOf(pointer, state, state->eagerWinner);
    }
}

void GestureArenaManager::_resolveByDefault(int pointer, _GestureArena* state) {
    if (_arenas.find(pointer) == _arenas.end()) {
        return; // Arena has already resolved
    }
    assert(_arenas[pointer].get() == state);
    assert(!state->isOpen);
    assert(state->members.size() == 1);
    _arenas.erase(pointer);
    _debugLogDiagnostic(pointer, "Default winner: " + std::to_string(reinterpret_cast<uintptr_t>(state->members.front())));
    state->members.front()->acceptGesture(pointer);
}

void GestureArenaManager::_resolveInFavorOf(int pointer, _GestureArena* state, GestureArenaMember* member) {
    assert(state == _arenas[pointer].get());
    assert(!state->eagerWinner || state->eagerWinner == member);
    assert(!state->isOpen);
    _arenas.erase(pointer);
    for (auto rejectedMember : state->members) {
        if (rejectedMember != member) {
            rejectedMember->rejectGesture(pointer);
        }
    }
    member->acceptGesture(pointer);
}

bool GestureArenaManager::_debugLogDiagnostic(int pointer, const std::string& message, _GestureArena* state) {
    if (debugPrintGestureArenaDiagnostics) {
        std::string logMessage = "Gesture arena " + std::to_string(pointer) + " ❙ " + message;
        if (state) {
            logMessage += " with " + std::to_string(state->members.size()) + " member(s).";
        }
        std::cout << logMessage << std::endl;
    }
    return true;
}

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

std::unique_ptr<GestureArenaEntry> CombiningGestureArenaMember::add(int pointer, std::unique_ptr<GestureArenaMember> member) {
    assert(!_resolved);
    assert(_pointer == pointer);
    _members.push_back(std::move(member));
    if (!_entry) {
        // _entry = GestureBinding::instance().gestureArena.add(pointer, this);
    }
    return std::make_unique<CombiningGestureArenaEntry>(this, _members.back().get());
}

void CombiningGestureArenaMember::resolve(GestureArenaMember* member, GestureDisposition disposition) {
    if (_resolved) {
        return;
    }
    switch (disposition) {
        case GestureDisposition::accepted:
            if (!_winner) {
                _winner = _owner->captain ? _owner->captain.get() : member;
            }
            _entry->resolve(disposition);
            break;
        case GestureDisposition::rejected:
            _members.erase(std::remove_if(_members.begin(), _members.end(),
                [member](const std::unique_ptr<GestureArenaMember>& m) {
                    return m.get() == member;
                }), _members.end());
            member->rejectGesture(_pointer);
            if (_members.empty()) {
                _entry->resolve(disposition);
            }
            break;
    }
}

// CombiningGestureArenaEntry implementation
void CombiningGestureArenaEntry::resolve(GestureDisposition disposition) {
    _combiner->resolve(_member, disposition);
}

// GestureArenaTeam implementation
std::unique_ptr<GestureArenaEntry> GestureArenaTeam::add(int pointer, std::unique_ptr<GestureArenaMember> member) {
    auto& combiner = _combiners[pointer];
    if (!combiner) {
        combiner = std::make_unique<CombiningGestureArenaMember>(this, pointer);
    }
    return combiner->add(pointer, std::move(member));
}

CombiningGestureArenaMember* GestureArenaTeam::removeCombiner(int pointer) {
    auto it = _combiners.find(pointer);
    if (it != _combiners.end()) {
        auto combiner = it->second.get();
        _combiners.erase(it);
        return combiner;
    }
    return nullptr;
}

} // namespace flutter