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
  
  // 如果只有一个成员,直接胜出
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
  
  // 如果只有一个成员,它胜出
  if (arena->members.size() == 1) {
    arena->members[0]->accept();
    arenas_.erase(pointer);
    return;
  }
  
  // 否则进入手势竞争
  startHoldTimer(pointer);
}

void GestureArenaManager::sweep(int pointer) {
  if (!arenas_.contains(pointer)) {
    return;
  }
  
  auto& arena = arenas_[pointer];
  
  // 找出最高优先级的手势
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
  // 300ms后进行扫荡
  scheduleMicrotask([=]() {
    sweep(pointer);
  }, std::chrono::milliseconds(300));
}

} // namespace flutter