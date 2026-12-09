#include "SaveManager.h"

#include <fstream>

#include "Ability.h"
#include "AreaStrike.h"
#include "Burn.h"
#include "Cell.h"
#include "Heal.h"
#include "Overload.h"
#include "RangedStrike.h"
#include "Shield.h"
#include "Slow.h"
#include "Status.h"
#include "Teleport.h"

int SaveManager::statusCode(const std::string& name) const {
	if (name == "Slow") return 1;
	if (name == "Burn") return 2;
	if (name == "Overload") return 3;
	if (name == "Shield") return 4;
	return 0;
}

int SaveManager::abilityCode(const std::string& name) const {
	if (name == "Heal") return 1;
	if (name == "Teleport") return 2;
	if (name == "Ranged Strike" || name == "RangedStrike") return 3;
	if (name == "Area Strike" || name == "AreaStrike") return 4;
	return 0;
}

Status* SaveManager::makeStatus(int code, int p1, int p2) const {
	if (code == 1 && p1 >= 0) return new Slow(p1);
	if (code == 2 && p1 >= 0 && p2 >= 0) return new Burn(p1, p2);
	if (code == 3) {
		Overload* ov = new Overload();
		if (p1 != 0) ov->consume();
		return ov;
	}
	if (code == 4 && p1 >= 0) return new Shield(p1);
	return nullptr;
}

Ability* SaveManager::makeAbility(int code, int level) const {
	if (level < 1 || level > 3) return nullptr;

	Ability* ab = nullptr;
	if (code == 1)
		ab = new Heal();
	else if (code == 2)
		ab = new Teleport();
	else if (code == 3)
		ab = new RangedStrike();
	else if (code == 4)
		ab = new AreaStrike();
	else
		return nullptr;

	for (int i = 1; i < level; ++i) {
		ab->upgrade();
	}
	return ab;
}

bool SaveManager::fail(std::string& err, const char* msg) const {
	err = msg;
	return false;
}

bool SaveManager::saveToFile(const std::string& filePath, const SavedGameState& state,
                             std::string& errorMessage) const {
	if (filePath.empty()) return fail(errorMessage, "Empty path.");
	if (!state.isValid()) return fail(errorMessage, "Invalid game state.");

	std::ofstream out(filePath);
	if (!out.is_open()) return fail(errorMessage, "Cannot open file.");

	int w = state.field.getWidth();
	int h = state.field.getHeight();
	const std::vector<std::vector<Cell>>& grid = state.field.getField();

	out << "SAVE_V2\n"
	    << state.level << ' ' << state.step << ' ' << state.factoryStep << ' ' << state.mode
	    << '\n';
	out << w << ' ' << h << '\n';

	for (int y = 0; y < h; ++y) {
		for (int x = 0; x < w; ++x) {
			const Cell& c = grid[y][x];
			const std::vector<CellStatusType>& cStats = c.getCellStatuses();
			out << (c.isPassable() ? 1 : 0) << ' ' << c.getResistance() << ' '
			    << (c.isFactory() ? 1 : 0) << ' ' << (c.getIsVisibleNow() ? 1 : 0) << ' '
			    << (c.getIsExplored() ? 1 : 0) << ' ' << cStats.size();
			for (size_t k = 0; k < cStats.size(); ++k) {
				out << ' ' << static_cast<int>(cStats[k]);
			}
			out << '\n';
		}
	}

	out << state.robots.size() << '\n';
	for (size_t i = 0; i < state.robots.size(); ++i) {
		const Robot* r = state.robots[i];
		if (r == nullptr) continue;

		out << static_cast<int>(r->getType()) << ' ' << r->getX() << ' ' << r->getY() << ' '
		    << r->getHealth() << ' ' << r->getMaxHealth() << ' ' << r->getEnergy() << ' '
		    << r->getMaxEnergy() << ' ' << r->getExp() << ' ' << r->getUpExp() << ' '
		    << r->getSpeed() << ' ' << r->getCurrentSpeed() << ' ' << r->getVisionRange() << '\n';

		const auto& stList = r->getStatuses();
		out << stList.size() << '\n';
		for (size_t j = 0; j < stList.size(); ++j) {
			int code = statusCode(stList[j]->getName());
			if (code == 0) return fail(errorMessage, "Unknown status.");
			int p1 = 1, p2 = 0;
			if (code == 1)
				p1 = stList[j]->isExpired() ? 0 : 1;
			else if (code == 2) {
				p1 = 3;
				p2 = 5;
			} else if (code == 3)
				p1 = stList[j]->isExpired() ? 1 : 0;
			else if (code == 4) {
				Shield* sh = dynamic_cast<Shield*>(stList[j]);
				p1 = sh ? sh->getAmount() : 0;
			}
			out << code << ' ' << p1 << ' ' << p2 << '\n';
		}

		const auto& abList = r->getAbilities();
		out << abList.size() << '\n';
		for (size_t j = 0; j < abList.size(); ++j) {
			int code = abilityCode(abList[j]->getName());
			if (code == 0) return fail(errorMessage, "Unknown ability.");
			out << code << ' ' << abList[j]->getLevel() << '\n';
		}
	}

	return out.good() ? true : fail(errorMessage, "Write error.");
}

bool SaveManager::loadFromFile(const std::string& filePath, SavedGameState& outState,
                               std::string& errorMessage) const {
	if (filePath.empty()) return fail(errorMessage, "Empty path.");

	std::ifstream in(filePath);
	if (!in.is_open()) return fail(errorMessage, "Cannot open file.");

	std::string header;
	if (!(in >> header) || (header != "SAVE_V2" && header != "SAVE_V1")) {
		return fail(errorMessage, "Bad header.");
	}

	SavedGameState temp;
	if (!(in >> temp.level >> temp.step >> temp.factoryStep))
		return fail(errorMessage, "Bad meta.");
	if (header == "SAVE_V2") {
		if (!(in >> temp.mode)) return fail(errorMessage, "Bad mode.");
	} else {
		temp.mode = 2;
	}

	int w = 0, h = 0;
	if (!(in >> w >> h) || w <= 0 || h <= 0) return fail(errorMessage, "Bad field size.");

	temp.field = Field(w, h);
	auto& grid = temp.field.getField();

	for (int y = 0; y < h; ++y) {
		for (int x = 0; x < w; ++x) {
			int pass = 0, res = 0, fac = 0, vis = 0, exp = 0, stCount = 0;
			if (!(in >> pass >> res >> fac >> vis >> exp >> stCount) || res < 0 || stCount < 0) {
				return fail(errorMessage, "Bad cell data.");
			}
			grid[y][x] = Cell(pass != 0, res);
			if (fac != 0) grid[y][x].setFactory();
			grid[y][x].setVisibleNow(vis != 0);
			grid[y][x].setExplored(exp != 0);

			for (int k = 0; k < stCount; ++k) {
				int stType = 0;
				if (!(in >> stType) || stType < 1 || stType > 4)
					return fail(errorMessage, "Bad cell status.");
				grid[y][x].addCellStatus(static_cast<CellStatusType>(stType));
			}
		}
	}

	int robotCount = 0;
	if (!(in >> robotCount) || robotCount < 0) return fail(errorMessage, "Bad robot count.");

	for (int i = 0; i < robotCount; ++i) {
		int t = 0, rx = 0, ry = 0, hp = 0, mHp = 0, en = 0, mEn = 0, exp = 0, upExp = 0, spd = 0,
		    cSpd = 0, vis = 0;
		if (!(in >> t >> rx >> ry >> hp >> mHp >> en >> mEn >> exp >> upExp >> spd >> cSpd >>
		      vis) ||
		    t < 1 || t > 3) {
			return fail(errorMessage, "Bad robot data.");
		}
		Robot* robot =
		    new Robot(hp, mHp, en, mEn, exp, upExp, spd, rx, ry, static_cast<RobotType>(t), vis);
		robot->setCurrentSpeed(cSpd);

		int stCount = 0;
		if (!(in >> stCount) || stCount < 0) {
			delete robot;
			return fail(errorMessage, "Bad statuses count.");
		}
		for (int j = 0; j < stCount; ++j) {
			int code = 0, p1 = 0, p2 = 0;
			if (!(in >> code >> p1 >> p2)) {
				delete robot;
				return fail(errorMessage, "Bad status.");
			}
			Status* st = makeStatus(code, p1, p2);
			if (!st) {
				delete robot;
				return fail(errorMessage, "Invalid status.");
			}
			robot->addStatus(st);
		}

		int abCount = 0;
		if (!(in >> abCount) || abCount < 0) {
			delete robot;
			return fail(errorMessage, "Bad abilities count.");
		}
		for (int j = 0; j < abCount; ++j) {
			int code = 0, lv = 0;
			if (!(in >> code >> lv)) {
				delete robot;
				return fail(errorMessage, "Bad ability.");
			}
			Ability* ab = makeAbility(code, lv);
			if (!ab) {
				delete robot;
				return fail(errorMessage, "Invalid ability.");
			}
			robot->addAbility(ab);
		}

		temp.robots.push_back(robot);
	}

	if (!temp.isValid()) {
		return fail(errorMessage, "Invalid loaded state.");
	}

	for (size_t i = 0; i < temp.robots.size(); ++i) {
		Robot* r = temp.robots[i];
		Cell& c = grid[r->getY()][r->getX()];
		if (c.hasRobot()) {
			return fail(errorMessage, "Robot overlap.");
		}
	}

	outState = temp;
	return true;
}