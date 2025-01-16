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

  // Add member to the specified pointer's arena
  void add(int pointer, GestureArenaMember* member);

  // Close the specified pointer's arena
  void close(int pointer);

  // Sweep the specified pointer's arena
  void sweep(int pointer);

private:
  // Start the delayed sweep timer
  void startHoldTimer(int pointer);

  // Store all arenas
  std::map<int, std::unique_ptr<GestureArena>> arenas_;
};

} // namespace flutter