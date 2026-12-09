#include "Map.h"

#include "Status.h"

namespace {
const char* RESET = "\033[0m";
const char* RED = "\033[31m";
const char* CYAN = "\033[36m";
const char* TOXIC_GREEN = "\033[38;5;118m";
}

void Map::printMap(std::ostream& out, Field& gamefield) {
	std::vector<std::vector<Cell>>& field = gamefield.getField();
	int height = gamefield.getHeight();
	int width = gamefield.getWidth();

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			Cell& cell = field[y][x];

			if (!cell.getIsVisibleNow() && !cell.getIsExplored()) {
				out << '?' << ' ';
			} else if (!cell.getIsVisibleNow() && cell.getIsExplored()) {
				if (cell.isFactory()) {
					out << 'F' << ' ';
				} else if (!cell.isPassable()) {
					if (mode == DisplayMode::Walls) {
						out << CYAN << '#' << RESET << ' ';
					} else {
						out << '#' << ' ';
					}
				} else {
					out << '#' << ' ';
				}
			} else {
				if (cell.isFactory()) {
					out << 'F' << ' ';
				} else if (cell.isPassable() && cell.hasRobot()) {
					RobotType t = cell.getRobot()->getType();

					if (mode == DisplayMode::Enemies && t == RobotType::Enemy) {
						out << RED << 'E' << RESET << ' ';
					} else {
						switch (t) {
							case RobotType::Player:
								out << 'Y' << ' ';
								break;
							case RobotType::Ally:
								out << 'A' << ' ';
								break;
							case RobotType::Enemy:
								out << 'E' << ' ';
								break;
						}
					}
				} else if (cell.isPassable()) {
					if (mode == DisplayMode::StatusCells && cell.hasStatuses()) {
						out << TOXIC_GREEN << '.' << RESET << ' ';
					} else {
						out << '.' << ' ';
					}
				} else {
					if (mode == DisplayMode::Walls) {
						out << CYAN << '#' << RESET << ' ';
					} else {
						out << '#' << ' ';
					}
				}
			}
		}
		out << '\n';
	}
}

void Map::printResistanceMap(std::ostream& out, Field& gamefield) {
	std::vector<std::vector<Cell>>& field = gamefield.getField();
	int height = gamefield.getHeight();
	int width = gamefield.getWidth();

	out << "\n=== RESISTANCE MAP ===\n";
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			Cell& cell = field[y][x];

			if (!cell.getIsVisibleNow() && !cell.getIsExplored()) {
				out << '?' << ' ';
			} else if (cell.isFactory()) {
				out << 'F' << ' ';
			} else if (!cell.isPassable()) {
				out << '#' << ' ';
			} else if (cell.getIsVisibleNow() && cell.hasRobot()) {
				switch (cell.getRobot()->getType()) {
					case RobotType::Player:
						out << 'Y' << ' ';
						break;
					case RobotType::Ally:
						out << 'A' << ' ';
						break;
					case RobotType::Enemy:
						out << 'E' << ' ';
						break;
				}
			} else if (!cell.getIsVisibleNow() && cell.getIsExplored()) {
				out << '#' << ' ';
			} else {
				int res = cell.getResistance();
				if (res > 0 && res < 4) {
					out << res << ' ';
				} else {
					out << '.' << ' ';
				}
			}
		}
		out << '\n';
	}
	out << '\n';
}

void Map::robotStats(std::ostream& out, Robot& robot) {
	char symbol = '?';
	switch (robot.getType()) {
		case RobotType::Player:
			symbol = 'Y';
			break;
		case RobotType::Ally:
			symbol = 'A';
			break;
		case RobotType::Enemy:
			symbol = 'E';
			break;
	}

	out << symbol << " stats:\n";
	out << "HP: " << robot.getHealth() << '/' << robot.getMaxHealth() << '\n';
	out << "Energy: " << robot.getEnergy() << '/' << robot.getMaxEnergy() << '\n';
	if (robot.isMaxLevel()) {
		out << "Exp: MAX" << '\n';
	} else {
		out << "Exp: " << robot.getExp() << '/' << robot.getUpExp() << '\n';
	}

	const std::vector<Status*>& statuses = robot.getStatuses();
	if (!statuses.empty()) {
		out << "Statuses:";
		for (size_t i = 0; i < statuses.size(); i++) {
			out << ' ' << statuses[i]->getName();
		}
		out << '\n';
	}

	out << "Current speed: " << robot.getCurrentSpeed() << '/' << robot.getSpeed() << "\n\n";
}

void Map::allRobotsStats(std::ostream& out, std::vector<Robot*>& robots) {
	for (size_t i = 0; i < robots.size(); ++i) {
		if (robots[i] != nullptr && !robots[i]->isDead()) {
			robotStats(out, *robots[i]);
		}
	}
}

void Map::cycleMode() {
	switch (mode) {
		case DisplayMode::Standard:
			mode = DisplayMode::Enemies;
			break;
		case DisplayMode::Enemies:
			mode = DisplayMode::Walls;
			break;
		case DisplayMode::Walls:
			mode = DisplayMode::StatusCells;
			break;
		case DisplayMode::StatusCells:
			mode = DisplayMode::Standard;
			break;
	}
}

std::string Map::getModeName() const {
	switch (mode) {
		case DisplayMode::Standard:
			return "Standard";
		case DisplayMode::Enemies:
			return "Enemies";
		case DisplayMode::Walls:
			return "Walls";
		case DisplayMode::StatusCells:
			return "StatusCells";
	}
	return "Standard";
}