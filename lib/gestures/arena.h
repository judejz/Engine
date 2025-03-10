#ifndef FLUTTER_LIB_GESTURES_ARENA_H_
#define FLUTTER_LIB_GESTURES_ARENA_H_

#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <cassert>

namespace keels {

// Forward declaration for GestureArenaManager
class GestureArenaManager;

// Enum for gesture disposition
enum class GestureDisposition {
    accepted,
    rejected
};

// Abstract base class for gesture arena members
class GestureArenaMember {
public:
    virtual ~GestureArenaMember() = default;

    // Called when this member wins the arena for the given pointer id.
    virtual void acceptGesture(int pointer) = 0;

    // Called when this member loses the arena for the given pointer id.
    virtual void rejectGesture(int pointer) = 0;

    virtual std::string getType() {
        return "GestureArenaMember";
    }
};

// Represents an entry in the gesture arena
class GestureArenaEntry {
public:
    GestureArenaEntry() = default;
    GestureArenaEntry(GestureArenaManager* arena, int pointer, GestureArenaMember* member);
    virtual ~GestureArenaEntry() = default;

    // Resolves the gesture arena entry with the given disposition
    virtual void resolve(GestureDisposition disposition);
    // void accept() { resolve(GestureDisposition::accepted); }
    // void reject() { resolve(GestureDisposition::rejected); }

// protected:
//     GestureArenaEntry(GestureArenaManager* arena, int pointer, GestureArenaMember* member);

private:
    GestureArenaManager* _arena;
    int _pointer;
    GestureArenaMember* _member;
};

// Internal representation of a gesture arena
class _GestureArena {
public:
    std::vector<GestureArenaMember*> members;
    bool isOpen = true;
    bool isHeld = false;
    bool hasPendingSweep = false;
    GestureArenaMember* eagerWinner = nullptr;

    void add(GestureArenaMember* member);
    std::string toString() const;
};

// Manages gesture arenas and resolves gesture conflicts
class GestureArenaManager {
public:
    // Adds a new member to the arena for the given pointer
    std::shared_ptr<GestureArenaEntry> add(int pointer, GestureArenaMember* member);

    // Closes the arena for the given pointer
    void close(int pointer);

    // Sweeps the arena, resolving it in favor of the first member
    void sweep(int pointer);

    // Holds the arena, preventing it from being swept
    void hold(int pointer);

    // Releases the hold on the arena, allowing it to be swept
    void release(int pointer);

private:
    std::unordered_map<int, std::shared_ptr<_GestureArena>> _arenas{};

    // Resolves the arena in favor of a specific member
    void _resolve(int pointer, GestureArenaMember* member, GestureDisposition disposition);

    // Attempts to resolve the arena
    void _tryToResolveArena(int pointer, _GestureArena* state);

    // Resolves the arena by default (when only one member remains)
    void _resolveByDefault(int pointer, _GestureArena* state);

    // Resolves the arena in favor of a specific member
    void _resolveInFavorOf(int pointer, _GestureArena* state, GestureArenaMember* member);

    // Debug logging function
    bool _debugLogDiagnostic(int pointer, const std::string& message, _GestureArena* state = nullptr);

    // Debug flag for logging
    static bool debugPrintGestureArenaDiagnostics;
    friend class GestureArenaEntry;
};

} // namespace keels

#endif // FLUTTER_LIB_GESTURES_ARENA_H_