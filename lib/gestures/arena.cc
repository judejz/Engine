#include "arena.h"

namespace keels {

// Initialize the debug flag
bool GestureArenaManager::debugPrintGestureArenaDiagnostics = false;

// GestureArenaEntry implementation
GestureArenaEntry::GestureArenaEntry(GestureArenaManager *arena, int pointer,
                                     GestureArenaMember *member)
    : _arena(arena), _pointer(pointer), _member(member) {}

void GestureArenaEntry::resolve(GestureDisposition disposition) {
    _arena->_resolve(_pointer, _member, disposition);
}

// _GestureArena implementation
void _GestureArena::add(GestureArenaMember *member) {
    assert(isOpen);
    members.push_back(member);
}

std::string _GestureArena::toString() const {
    std::string buffer;
    if (members.empty()) {
        buffer += "<empty>";
    } else {
        for (const auto &member : members) {
            // if (member == eagerWinner) {
            //     buffer += std::to_string(reinterpret_cast<uintptr_t>(member))
            //     + " (eager winner), ";
            // } else {
            //     buffer += std::to_string(reinterpret_cast<uintptr_t>(member))
            //     + ", ";
            // }
        }
        buffer = buffer.substr(0, buffer.length() -
                                      2); // Remove trailing comma and space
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
std::shared_ptr<GestureArenaEntry>
GestureArenaManager::add(int pointer, GestureArenaMember *member) {
    // auto& state = _arenas[pointer];
    // if (!state) {
    //     state = std::make_unique<_GestureArena>();
    //     _debugLogDiagnostic(pointer, "★ Opening new gesture arena.");
    // }
    // state->add(member);
    // _debugLogDiagnostic(pointer, "Adding: " +
    // std::to_string(reinterpret_cast<uintptr_t>(member))); return
    // std::make_unique<GestureArenaEntry>(this, pointer, member);
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        // assert(_debugLogDiagnostic(pointer, "★ Opening new gesture arena."));
        auto newArena = std::make_shared<_GestureArena>();
        it = _arenas.emplace(pointer, std::move(newArena)).first;
    }
    _GestureArena &state = *(it->second);
    state.add(member);
    //_debugLogDiagnostic(pointer, "Adding: " +
    // std::to_string(reinterpret_cast<uintptr_t>(member)));
    return std::make_shared<GestureArenaEntry>(this, pointer, member);
}

void GestureArenaManager::close(int pointer) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena either never existed or has been resolved
    }
    auto &state = it->second;
    state->isOpen = false;
    //_debugLogDiagnostic(pointer, "Closing", state.get());
    _tryToResolveArena(pointer, state.get());
}

void GestureArenaManager::sweep(int pointer) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena either never existed or has been resolved
    }
    auto &state = it->second;
    assert(!state->isOpen);
    if (state->isHeld) {
        state->hasPendingSweep = true;
        //_debugLogDiagnostic(pointer, "Delaying sweep", state.get());
        return; // Arena is being held for a long-lived member
    }
    //_debugLogDiagnostic(pointer, "Sweeping", state.get());
    // _arenas.erase(it);
    if (!state->members.empty()) {
        // First member wins
        //_debugLogDiagnostic(pointer, "Winner: " +
        // std::to_string(reinterpret_cast<uintptr_t>(state->members.front())));
        state->members.front()->acceptGesture(pointer);
        // Reject all other members
        for (size_t i = 1; i < state->members.size(); ++i) {
            state->members[i]->rejectGesture(pointer);
        }
    }
    _arenas.erase(it);
}

void GestureArenaManager::hold(int pointer) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena either never existed or has been resolved
    }
    auto &state = it->second;
    state->isHeld = true;
    //_debugLogDiagnostic(pointer, "Holding", state.get());
}

void GestureArenaManager::release(int pointer) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena either never existed or has been resolved
    }
    auto &state = it->second;
    state->isHeld = false;
    //_debugLogDiagnostic(pointer, "Releasing", state.get());
    if (state->hasPendingSweep) {
        sweep(pointer);
    }
}

void GestureArenaManager::_resolve(int pointer, GestureArenaMember *member,
                                   GestureDisposition disposition) {
    auto it = _arenas.find(pointer);
    if (it == _arenas.end()) {
        return; // Arena has already resolved
    }
    auto &state = it->second;
    assert(std::find(state->members.begin(), state->members.end(), member) !=
           state->members.end());
    switch (disposition) {
    case GestureDisposition::accepted:
        // //_debugLogDiagnostic(pointer, "Accepting: " +
        // std::to_string(reinterpret_cast<uintptr_t>(member)));
        if (state->isOpen) {
            if (!state->eagerWinner) {
                state->eagerWinner = member;
            }
        } else {
            // //_debugLogDiagnostic(pointer, "Self-declared winner: " +
            // std::to_string(reinterpret_cast<uintptr_t>(member)));
            _resolveInFavorOf(pointer, state.get(), member);
        }
        break;
    case GestureDisposition::rejected:
        // //_debugLogDiagnostic(pointer, "Rejecting: " +
        // std::to_string(reinterpret_cast<uintptr_t>(member)));
        for (auto it = state->members.begin(); it != state->members.end();
             ++it) {
            if (*it == member) {
                state->members.erase(it);
                break;
            }
        }
        member->rejectGesture(pointer);
        if (!state->isOpen) {
            _tryToResolveArena(pointer, state.get());
        }
        // state->members.erase(std::remove(state->members.begin(),
        // state->members.end(), member), state->members.end());
        break;
    }
}

void GestureArenaManager::_tryToResolveArena(int pointer,
                                             _GestureArena *state) {
    assert(_arenas[pointer].get() == state);
    assert(!state->isOpen);
    if (state->members.size() == 1) {
        // Resolve by default if only one member remains
        _resolveByDefault(pointer, state);
    } else if (state->members.empty()) {
        _arenas.erase(pointer);
        //_debugLogDiagnostic(pointer, "Arena empty.");
    } else if (state->eagerWinner) {
        //_debugLogDiagnostic(pointer, "Eager winner: " +
        // std::to_string(reinterpret_cast<uintptr_t>(state->eagerWinner)));
        _resolveInFavorOf(pointer, state, state->eagerWinner);
    }
}

void GestureArenaManager::_resolveByDefault(int pointer, _GestureArena *state) {
    if (_arenas.find(pointer) == _arenas.end()) {
        return; // Arena has already resolved
    }
    assert(_arenas[pointer].get() == state);
    assert(!state->isOpen);
    assert(state->members.size() == 1);
    // _arenas.erase(pointer);
    //_debugLogDiagnostic(pointer, "Default winner: " +
    // std::to_string(reinterpret_cast<uintptr_t>(state->members.front())));
    state->members.front()->acceptGesture(pointer);
    _arenas.erase(pointer);
}

void GestureArenaManager::_resolveInFavorOf(int pointer, _GestureArena *state,
                                            GestureArenaMember *member) {
    assert(state == _arenas[pointer].get());
    assert(!state->eagerWinner || state->eagerWinner == member);
    assert(!state->isOpen);
    auto mems = _arenas[pointer];
    _arenas.erase(pointer);
    for (auto rejectedMember : mems->members) {
        std::cout << rejectedMember << std::endl;
        if (rejectedMember != member) {
            rejectedMember->rejectGesture(pointer);
        }
        std::cout << rejectedMember << std::endl;
    }
    member->acceptGesture(pointer);
    // _arenas.erase(pointer);
}

bool GestureArenaManager::_debugLogDiagnostic(int pointer,
                                              const std::string &message,
                                              _GestureArena *state) {
    if (debugPrintGestureArenaDiagnostics) {
        std::string logMessage =
            "Gesture arena " + std::to_string(pointer) + " ❙ " + message;
        if (state) {
            logMessage += " with " + std::to_string(state->members.size()) +
                          " member(s).";
        }
        std::cout << logMessage << std::endl;
    }
    return true;
}

} // namespace keels