#pragma once

#include <string>

#include "LevelGenerator.h"

class FixedLevelGenerator {
   private:
	std::string filePath;

   public:
	explicit FixedLevelGenerator(const std::string& path = "level_1.txt");
	bool hasNextLevel(int currentLevel) const;
	Field* generateLevel(int level, std::vector<Robot*>& robots, int playerAbilityChoice);
};