// gesture_arena_manager.h
#pragma once

#include "gesture_arena_member.h"
#include <map>
#include <memory>

namespace flutter {

class GestureArena;

class GestureArenaManager {
public:
  GestureArenaManager() = default;
  ~GestureArenaManager() = default;

  // 添加成员到指定pointer的竞技场
  void add(int pointer, GestureArenaMember* member);
  
  // 关闭指定pointer的竞技场
  void close(int pointer);
  
  // 扫荡指定pointer的竞技场
  void sweep(int pointer);

private:
  // 启动延迟扫荡定时器
  void startHoldTimer(int pointer);
  
  // 存储所有竞技场
  std::map<int, std::unique_ptr<GestureArena>> arenas_;
};

} // namespace flutter