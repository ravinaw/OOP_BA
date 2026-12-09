#pragma once

#include "LevelGenerator.h"

class EndlessLevelGenerator {
   private:
	LevelGenerator baseGen;
	int maxSize;

   public:
	explicit EndlessLevelGenerator(int sizeLimit = 35);
	bool hasNextLevel(int currentLevel) const;
	Field* generateLevel(int level, std::vector<Robot*>& robots, int playerAbilityChoice);
};