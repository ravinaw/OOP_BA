#include "FixedLevelGenerator.h"

#include <fstream>

#include "Cell.h"
#include "Heal.h"
#include "Robot.h"

FixedLevelGenerator::FixedLevelGenerator(const std::string& path)
    : filePath(path.empty() ? "level_1.txt" : path) {}

bool FixedLevelGenerator::hasNextLevel(int currentLevel) const {
	(void)currentLevel;
	return false;
}

Field* FixedLevelGenerator::generateLevel(int level, std::vector<Robot*>& robots,
                                          int playerAbilityChoice) {
	(void)level;
	std::ifstream in(filePath);
	if (!in.is_open()) return nullptr;

	int w = 0, h = 0, fx = -1, fy = -1;
	if (!(in >> w >> h >> fx >> fy) || w <= 0 || h <= 0) return nullptr;

	Field* field = new Field(w, h);
	std::vector<std::vector<Cell>>& grid = field->getField();

	for (int y = 0; y < h; y++) {
		std::string row;
		if (!(in >> row) || static_cast<int>(row.size()) != w) {
			delete field;
			return nullptr;
		}
		for (int x = 0; x < w; x++) {
			char ch = row[x];
			if (ch == '#') {
				grid[y][x] = Cell(false);
			} else if (ch == '.') {
				grid[y][x] = Cell(true);
			} else {
				delete field;
				return nullptr;
			}
		}
	}

	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			int res = 0;
			if (!(in >> res) || res < 1) {
				delete field;
				return nullptr;
			}
			if (grid[y][x].isPassable()) {
				grid[y][x].setResistance(res);
			}
		}
	}

	if (fx != -1 || fy != -1) {
		if (fx < 0 || fx >= w || fy < 0 || fy >= h || !grid[fy][fx].isPassable()) {
			delete field;
			return nullptr;
		}
		field->getFactory().createFactory(fx, fy, *field);
	}

	int robotCount = 0;
	if (!(in >> robotCount) || robotCount < 1) {
		delete field;
		return nullptr;
	}

	std::vector<Robot*> loadedRobots;
	bool hasPlayer = false;

	for (int i = 0; i < robotCount; i++) {
		int typeInt = 0, rx = 0, ry = 0, hp = 0, mHp = 0, en = 0, mEn = 0, spd = 0, vis = 0;
		if (!(in >> typeInt >> rx >> ry >> hp >> mHp >> en >> mEn >> spd >> vis) || typeInt < 1 ||
		    typeInt > 3 || rx < 0 || rx >= w || ry < 0 || ry >= h || mHp < 1 || hp <= 0 ||
		    hp > mHp || mEn < 1 || en < 0 || en > mEn || spd < 0 || vis < 0) {
			for (size_t k = 0; k < loadedRobots.size(); k++) delete loadedRobots[k];
			delete field;
			return nullptr;
		}

		if (!grid[ry][rx].isPassable() || grid[ry][rx].isFactory() || grid[ry][rx].hasRobot()) {
			for (size_t k = 0; k < loadedRobots.size(); k++) delete loadedRobots[k];
			delete field;
			return nullptr;
		}

		RobotType rType = static_cast<RobotType>(typeInt);
		Robot* r = new Robot(hp, mHp, en, mEn, 0, 50, spd, rx, ry, rType, vis);
		if (rType == RobotType::Player) {
			r->addAbility(LevelGenerator::createAbility(playerAbilityChoice));
			hasPlayer = true;
		} else {
			r->addAbility(new Heal(20));
		}

		field->placeRobot(*r, rx, ry);
		loadedRobots.push_back(r);
	}

	if (!hasPlayer) {
		for (size_t k = 0; k < loadedRobots.size(); k++) delete loadedRobots[k];
		delete field;
		return nullptr;
	}

	robots = loadedRobots;
	return field;
}