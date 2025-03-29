#ifndef FLUTTER_LIB_GESTURES_TEAM_H_
#define FLUTTER_LIB_GESTURES_TEAM_H_

#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <cassert>
#include "arena.h"

namespace keels {

class CombiningGestureArenaMember;
class CombiningGestureArenaEntry;
// GestureArenaTeam implementation
class GestureArenaTeam : public std::enable_shared_from_this<GestureArenaTeam> {
public:
    std::shared_ptr<GestureArenaEntry> add(int pointer, std::shared_ptr<GestureArenaMember> member);
    std::shared_ptr<CombiningGestureArenaMember> removeCombiner(int pointer);
    std::shared_ptr<GestureArenaMember> captain;

private:
    std::unordered_map<int, std::shared_ptr<CombiningGestureArenaMember>> _combiners;
};

// CombiningGestureArenaMember implementation
class CombiningGestureArenaMember : public GestureArenaMember, public std::enable_shared_from_this<CombiningGestureArenaMember> {
public:
    CombiningGestureArenaMember(std::shared_ptr<GestureArenaTeam> owner, int pointer)
        : _owner(owner), _pointer(pointer), _resolved(false), _winner(nullptr) {}

    void acceptGesture(int pointer) override;
    void rejectGesture(int pointer) override;

    void close();
    std::shared_ptr<CombiningGestureArenaEntry> add(int pointer, std::shared_ptr<GestureArenaMember> member);
    void resolve(std::shared_ptr<GestureArenaMember> member, GestureDisposition disposition);

    std::string getType() override {
        return "CombiningGestureArenaMember";
    }

private:
    std::shared_ptr<GestureArenaTeam> _owner;
    std::vector<std::shared_ptr<GestureArenaMember>> _members;
    int _pointer;
    bool _resolved;
    std::shared_ptr<GestureArenaMember> _winner;
    std::shared_ptr<GestureArenaEntry> _entry;
};

// CombiningGestureArenaEntry implementation
class CombiningGestureArenaEntry : public GestureArenaEntry {
public:
    CombiningGestureArenaEntry(std::shared_ptr<CombiningGestureArenaMember> combiner, std::shared_ptr<GestureArenaMember> member)
        : GestureArenaEntry(), _combiner(combiner), _member(member) {}

    void resolve(GestureDisposition disposition) override;

private:
    std::shared_ptr<CombiningGestureArenaMember> _combiner;
    std::shared_ptr<GestureArenaMember> _member;
};

} // namespace keels

#endif // FLUTTER_LIB_GESTURES_TEAM_H_