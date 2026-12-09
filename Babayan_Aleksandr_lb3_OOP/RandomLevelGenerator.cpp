#include "RandomLevelGenerator.h"

RandomLevelGenerator::RandomLevelGenerator(int levelsCount)
    : maxLevels(levelsCount > 0 ? levelsCount : 1) {}

bool RandomLevelGenerator::hasNextLevel(int currentLevel) const { return currentLevel < maxLevels; }

Field* RandomLevelGenerator::generateLevel(int level, std::vector<Robot*>& robots,
                                           int playerAbilityChoice) {
	if (level < 1 || level > maxLevels) return nullptr;
	return baseGen.generateLevel(level, robots, playerAbilityChoice, 35);
}