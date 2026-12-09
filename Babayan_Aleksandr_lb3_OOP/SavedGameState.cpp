#include "SavedGameState.h"

#include "Cell.h"

void clearRobots(std::vector<Robot*>& robots) {
	for (size_t i = 0; i < robots.size(); ++i) {
		delete robots[i];
	}
	robots.clear();
}

void copyRobots(const std::vector<Robot*>& src, std::vector<Robot*>& dst) {
	clearRobots(dst);
	for (size_t i = 0; i < src.size(); ++i) {
		if (src[i] != nullptr) {
			dst.push_back(new Robot(*src[i]));
		}
	}
}

SavedGameState::~SavedGameState() { clearRobots(robots); }

SavedGameState::SavedGameState(const SavedGameState& other)
    : level(other.level),
      step(other.step),
      factoryStep(other.factoryStep),
      mode(other.mode),
      field(other.field) {
	copyRobots(other.robots, robots);
}

SavedGameState& SavedGameState::operator=(const SavedGameState& other) {
	if (this != &other) {
		level = other.level;
		step = other.step;
		factoryStep = other.factoryStep;
		mode = other.mode;
		field = other.field;
		copyRobots(other.robots, robots);
	}
	return *this;
}

bool SavedGameState::isValid() const {
	int w = field.getWidth();
	int h = field.getHeight();
	if (level < 1 || step < 0 || factoryStep < 1 || mode < 1 || mode > 3 || w <= 0 || h <= 0) {
		return false;
	}

	const std::vector<std::vector<Cell>>& grid = field.getField();
	if (static_cast<int>(grid.size()) != h) return false;

	for (int y = 0; y < h; ++y) {
		if (static_cast<int>(grid[y].size()) != w) return false;
		for (int x = 0; x < w; ++x) {
			if (grid[y][x].getResistance() < 0) return false;
		}
	}

	bool hasPlayer = false;
	for (size_t i = 0; i < robots.size(); ++i) {
		const Robot* r = robots[i];
		if (r == nullptr) return false;

		int x = r->getX();
		int y = r->getY();
		if (x < 0 || x >= w || y < 0 || y >= h) return false;
		if (!grid[y][x].isPassable() || grid[y][x].isFactory()) return false;
		if (r->getMaxHealth() < 1 || r->getMaxEnergy() < 1 || r->getUpExp() < 1) return false;
		if (r->getHealth() < 0 || r->getHealth() > r->getMaxHealth()) return false;
		if (r->getEnergy() < 0 || r->getEnergy() > r->getMaxEnergy()) return false;
		if (r->getExp() < 0 || r->getSpeed() < 0 || r->getVisionRange() < 0) return false;
		if (r->getType() == RobotType::Player) hasPlayer = true;
	}
	return hasPlayer;
}