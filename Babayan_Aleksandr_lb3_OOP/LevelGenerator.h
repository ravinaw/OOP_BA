#pragma once

#include <random>
#include <vector>

#include "Ability.h"
#include "Cell.h"
#include "Factory.h"
#include "Field.h"
#include "Robot.h"

class LevelGenerator {
   private:
	std::mt19937 gen;
	bool findFreeCell(Field& field, int& outX, int& outY);
	void generateRobots(int level, int maxN, std::vector<Robot*>& robots, Field& field,
	                    int playerAbilityChoice);

   public:
	LevelGenerator();
	LevelGenerator(const LevelGenerator&) = default;
	LevelGenerator& operator=(const LevelGenerator&) = default;
	Field* generateLevel(int level, std::vector<Robot*>& robots, int playerAbilityChoice,
	                     int maxSize = 40);
	static Ability* createAbility(int choice);
};