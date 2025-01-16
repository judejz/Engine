// gesture_team.cpp
#include "gesture_team.h"

namespace flutter {

void GestureArenaTeam::add(GestureArenaMember* member) {
  members_.push_back(member);
}

void GestureArenaTeam::resolve(GestureDisposition disposition) {
  if (disposition == GestureDisposition::kAccept) {
    for (auto* member : members_) {
      member->accept();
    }
  } else {
    for (auto* member : members_) {
      member->reject(); 
    }
  }
}

void GestureArenaTeam::clear() {
  members_.clear();
}

} // namespace flutter