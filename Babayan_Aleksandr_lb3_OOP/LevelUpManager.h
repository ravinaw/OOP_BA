#pragma once

#include <vector>

#include "Robot.h"
#include "Types.h"

class LevelUpManager {
   public:
	bool canLevelUp(const Robot* player) const;
	int getAbilityCount(const Robot* player) const;
	void applyLevelUp(Robot* player, int choice, int subChoice,
	                  std::vector<GameEventData>& events);
};