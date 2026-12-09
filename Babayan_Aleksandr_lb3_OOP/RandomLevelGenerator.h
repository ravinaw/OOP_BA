#pragma once

#include "LevelGenerator.h"

class RandomLevelGenerator {
   private:
	LevelGenerator baseGen;
	int maxLevels;

   public:
	explicit RandomLevelGenerator(int levelsCount = 5);
	bool hasNextLevel(int currentLevel) const;
	Field* generateLevel(int level, std::vector<Robot*>& robots, int playerAbilityChoice);
};