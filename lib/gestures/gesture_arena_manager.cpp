// gesture_arena_manager.cpp
#include "gesture_arena_manager.h"

namespace flutter {

class GestureArenaEntry {
public:
  GestureArenaEntry(GestureArenaMember* member,
                    GestureArenaTeam* team = nullptr)
      : member_(member), team_(team) {}

  void resolve(GestureDisposition disposition) {
    if (team_) {
      team_->resolve(disposition);
    } else {
      member_->accept();
    }
  }

private:
  GestureArenaMember* member_;
  GestureArenaTeam* team_;
};

void GestureArenaManager::add(int pointer, GestureArenaMember* member) {
  if (!arenas_.contains(pointer)) {
    arenas_[pointer] = std::make_unique<GestureArena>();
  }

  auto& arena = arenas_[pointer];
  arena->add(member);

  // If there is only one member, it wins directly
  if (arena->members.size() == 1) {
    scheduleMicrotask([=]() {
      if (arena->isOpen) {
        close(pointer);
      }
    });
  }
}

void GestureArenaManager::close(int pointer) {
  if (!arenas_.contains(pointer)) {
    return;
  }

  auto& arena = arenas_[pointer];
  arena->isOpen = false;

  // If there is only one member, it wins
  if (arena->members.size() == 1) {
    arena->members[0]->accept();
    arenas_.erase(pointer);
    return;
  }

  // Otherwise, enter gesture competition
  startHoldTimer(pointer);
}

void GestureArenaManager::sweep(int pointer) {
  if (!arenas_.contains(pointer)) {
    return;
  }

  auto& arena = arenas_[pointer];

  // Find the gesture with the highest priority
  GestureArenaMember* winner = nullptr;
  int maxPriority = -1;

  for (auto* member : arena->members) {
    int priority = member->priority();
    if (priority > maxPriority) {
      maxPriority = priority;
      winner = member;
    }
  }

  if (winner) {
    winner->accept();
    for (auto* member : arena->members) {
      if (member != winner) {
        member->reject();
      }
    }
  }

  arenas_.erase(pointer);
}

void GestureArenaManager::startHoldTimer(int pointer) {
  // Sweep after 300ms
  scheduleMicrotask([=]() {
    sweep(pointer);
  }, std::chrono::milliseconds(300));
}

} // namespace flutter