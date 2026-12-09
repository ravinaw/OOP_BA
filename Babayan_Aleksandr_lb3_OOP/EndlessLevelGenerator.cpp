#include "EndlessLevelGenerator.h"

EndlessLevelGenerator::EndlessLevelGenerator(int sizeLimit)
    : maxSize(sizeLimit > 8 ? sizeLimit : 8) {}

bool EndlessLevelGenerator::hasNextLevel(int currentLevel) const {
	(void)currentLevel;
	return true;
}

Field* EndlessLevelGenerator::generateLevel(int level, std::vector<Robot*>& robots,
                                            int playerAbilityChoice) {
	if (level < 1) return nullptr;
	return baseGen.generateLevel(level, robots, playerAbilityChoice, maxSize);
}