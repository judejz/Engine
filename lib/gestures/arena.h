#ifndef ARENA_H
#define ARENA_H

#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <cassert>

namespace flutter {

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
};

// Represents an entry in the gesture arena
class GestureArenaEntry {
public:
    GestureArenaEntry() = default;
    GestureArenaEntry(GestureArenaManager* arena, int pointer, GestureArenaMember* member);
    virtual ~GestureArenaEntry() = default;

    // Resolves the gesture arena entry with the given disposition
    virtual void resolve(GestureDisposition disposition);
    void accept() { resolve(GestureDisposition::accepted); }
    void reject() { resolve(GestureDisposition::rejected); }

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
    std::unique_ptr<GestureArenaEntry> add(int pointer, GestureArenaMember* member);

    // Closes the arena for the given pointer
    void close(int pointer);

    // Sweeps the arena, resolving it in favor of the first member
    void sweep(int pointer);

    // Holds the arena, preventing it from being swept
    void hold(int pointer);

    // Releases the hold on the arena, allowing it to be swept
    void release(int pointer);

private:
    std::unordered_map<int, std::unique_ptr<_GestureArena>> _arenas;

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

// CombiningGestureArenaMember implementation
class CombiningGestureArenaMember : public GestureArenaMember {
public:
    CombiningGestureArenaMember(class GestureArenaTeam* owner, int pointer)
        : _owner(owner), _pointer(pointer), _resolved(false), _winner(nullptr) {}

    void acceptGesture(int pointer) override;
    void rejectGesture(int pointer) override;

    void close();
    std::unique_ptr<GestureArenaEntry> add(int pointer, std::unique_ptr<GestureArenaMember> member);
    void resolve(GestureArenaMember* member, GestureDisposition disposition);

private:
    class GestureArenaTeam* _owner;
    std::vector<std::unique_ptr<GestureArenaMember>> _members;
    int _pointer;
    bool _resolved;
    GestureArenaMember* _winner;
    std::unique_ptr<GestureArenaEntry> _entry;
};

// CombiningGestureArenaEntry implementation
class CombiningGestureArenaEntry : public GestureArenaEntry {
public:
    CombiningGestureArenaEntry(class CombiningGestureArenaMember* combiner, GestureArenaMember* member)
        : GestureArenaEntry(), _combiner(combiner), _member(member) {}

    void resolve(GestureDisposition disposition) override;

private:
    class CombiningGestureArenaMember* _combiner;
    GestureArenaMember* _member;
};

// GestureArenaTeam implementation
class GestureArenaTeam {
public:
    std::unique_ptr<GestureArenaEntry> add(int pointer, std::unique_ptr<GestureArenaMember> member);
    CombiningGestureArenaMember* removeCombiner(int pointer);

    std::shared_ptr<GestureArenaMember> captain;

private:
    std::unordered_map<int, std::unique_ptr<CombiningGestureArenaMember>> _combiners;
};

} // namespace flutter

#endif // ARENA_H