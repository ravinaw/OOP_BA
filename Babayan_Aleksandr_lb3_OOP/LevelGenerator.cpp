#include "LevelGenerator.h"

#include <algorithm>
#include <random>

#include "AreaStrike.h"
#include "Heal.h"
#include "RangedStrike.h"
#include "Teleport.h"

LevelGenerator::LevelGenerator() : gen(std::random_device{}()) {}

bool LevelGenerator::findFreeCell(Field& field, int& outX, int& outY) {
	for (int attempt = 0; attempt < 150; attempt++) {
		int x = std::uniform_int_distribution<int>(0, field.getWidth() - 1)(gen);
		int y = std::uniform_int_distribution<int>(0, field.getHeight() - 1)(gen);

		const Cell& cell = field.getField()[y][x];
		if (cell.isPassable() && !cell.hasRobot() && !cell.isFactory()) {
			outX = x;
			outY = y;
			return true;
		}
	}
	return false;
}

void LevelGenerator::generateRobots(int level, int maxN, std::vector<Robot*>& robots, Field& field,
                                    int playerAbilityChoice) {
	int playerX = 0, playerY = 0;
	int baseSpeed = std::uniform_int_distribution<int>(2, 4)(gen);
	if (findFreeCell(field, playerX, playerY)) {
		Robot* player =
		    new Robot(100, 100, 50, 50, 0, 50, baseSpeed, playerX, playerY, RobotType::Player, 4);
		field.placeRobot(*player, playerX, playerY);
		player->addAbility(LevelGenerator::createAbility(playerAbilityChoice));
		robots.push_back(player);
	}

	int minEnemies = std::min(maxN, 1 + (level - 1));
	int count = std::uniform_int_distribution<int>(minEnemies, std::max(minEnemies, maxN))(gen);

	int enemyRank = std::max(1, level);
	int enemyHp = 80 + (enemyRank - 1) * 30;
	int enemyMaxHp = enemyHp;
	int enemyMaxEnergy = 50 + (enemyRank - 1) * 10;
	int enemyUpExp = 50 + (enemyRank - 1) * 25;

	for (int i = 0; i < count; i++) {
		int x = 0;
		int y = 0;
		RobotType type = RobotType::Enemy;
		int speed = std::uniform_int_distribution<int>(1, std::min(5, 2 + level / 2))(gen);

		double allyChance = std::max(0.1, 0.35 - 0.05 * (level - 1));
		if (std::bernoulli_distribution(allyChance)(gen)) {
			type = RobotType::Ally;
		}

		if (findFreeCell(field, x, y)) {
			int hp = (type == RobotType::Enemy) ? enemyHp : 100;
			int mHp = (type == RobotType::Enemy) ? enemyMaxHp : 100;
			int mEn = (type == RobotType::Enemy) ? enemyMaxEnergy : 50;
			int uExp = (type == RobotType::Enemy) ? enemyUpExp : 50;
			Robot* robot = new Robot(hp, mHp, mEn, mEn, 0, uExp, speed, x, y, type, 3);
			field.placeRobot(*robot, x, y);

			if (std::bernoulli_distribution(0.5)(gen)) {
				robot->addAbility(new Heal(20));
			} else {
				robot->addAbility(new Teleport(5));
			}

			robots.push_back(robot);
		}
	}
}

Field* LevelGenerator::generateLevel(int level, std::vector<Robot*>& robots,
                                     int playerAbilityChoice, int maxSize) {
	if (level < 1) return nullptr;

	double scaleMultiplier = 1.0 + 0.35 * (level - 1);
	int minSide = std::min(maxSize - 2, std::max(6, static_cast<int>(6 * scaleMultiplier)));
	int maxSide = std::min(maxSize, std::max(minSide + 2, static_cast<int>(16 * scaleMultiplier)));

	int width = std::uniform_int_distribution<int>(minSide, maxSide)(gen);
	int height = std::uniform_int_distribution<int>(minSide, maxSide)(gen);

	Field* field = new Field(width, height);
	field->getFactory().createFactory(width - 2, 0, *field);

	double wallProb = std::min(0.35, 0.15 + 0.03 * (level - 1));
	for (int y = 1; y < height - 1; y++) {
		for (int x = 1; x < width - 1; x++) {
			if (std::bernoulli_distribution(wallProb)(gen) &&
			    !field->getField()[y][x].isFactory()) {
				field->getField()[y][x] = Cell(false);
			}
		}
	}

	double resProb = std::min(0.45, 0.20 + 0.04 * (level - 1));
	std::uniform_int_distribution<int> resDist(1, 3);
	for (int y = 1; y < height - 1; y++) {
		for (int x = 1; x < width - 1; x++) {
			Cell& cell = field->getField()[y][x];
			if (!cell.isFactory() && cell.isPassable()) {
				int rVal = std::bernoulli_distribution(resProb)(gen) ? resDist(gen) : 1;
				cell.setResistance(rVal);
			}
		}
	}

	double statusProb = std::min(0.50, 0.25 + 0.04 * (level - 1));
	std::uniform_int_distribution<int> stDist(1, 4);
	std::bernoulli_distribution firstStatusProb(std::min(0.85, statusProb));
	std::bernoulli_distribution secondStatusProb(std::min(0.35, statusProb * 0.4));

	for (int y = 1; y < height - 1; y++) {
		for (int x = 1; x < width - 1; x++) {
			Cell& cell = field->getField()[y][x];
			if (cell.isFactory() || !cell.isPassable()) {
				continue;
			}

			if (firstStatusProb(gen)) {
				CellStatusType s1 = static_cast<CellStatusType>(stDist(gen));
				cell.addCellStatus(s1);

				if (secondStatusProb(gen)) {
					CellStatusType s2 = static_cast<CellStatusType>(stDist(gen));
					if (s2 != s1) {
						cell.addCellStatus(s2);
					}
				}
			}
		}
	}

	if (width >= 3 && height >= 3) {
		field->getField()[2][width - 2] = Cell(true);
	}

	int maxN = std::min(40, std::max(3, (width * height) / 10 + level));
	generateRobots(level, maxN, robots, *field, playerAbilityChoice);

	return field;
}

Ability* LevelGenerator::createAbility(int choice) {
	if (choice == 2) return new Teleport(5);
	if (choice == 3) return new RangedStrike(10, 3);
	if (choice == 4) return new AreaStrike(1, 10);
	return new Heal(20);
}