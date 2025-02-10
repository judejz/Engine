#ifndef TEAM_H
#define TEAM_H

#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <cassert>
#include "arena.h"

namespace keels {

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

} // namespace keels

#endif // TEAM_H