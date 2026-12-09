#include "VisibilityManager.h"

#include <algorithm>
#include <cmath>

#include "Cell.h"
#include "Field.h"
#include "Robot.h"

void VisibilityManager::updateVisibility(Field& field, const std::vector<Robot*>& playerRobots) {
	int height = field.getHeight();
	int width = field.getWidth();

	std::vector<std::vector<Cell>>& cells = field.getField();

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			cells[y][x].setVisibleNow(false);
		}
	}

	for (const Robot* robot : playerRobots) {
		if (robot != nullptr) {
			calculateRobotVision(field, *robot);
		}
	}
}

void VisibilityManager::calculateRobotVision(Field& field, const Robot& robot) {
	int rx = robot.getX();
	int ry = robot.getY();
	int visionRange = robot.getVisionRange();

	int height = field.getHeight();
	int width = field.getWidth();
	std::vector<std::vector<Cell>>& cells = field.getField();

	int startY = std::max(0, ry - visionRange);
	int endY = std::min(height - 1, ry + visionRange);
	int startX = std::max(0, rx - visionRange);
	int endX = std::min(width - 1, rx + visionRange);

	for (int y = startY; y <= endY; ++y) {
		for (int x = startX; x <= endX; ++x) {
			int distance = std::abs(x - rx) + std::abs(y - ry);

			if (distance <= visionRange) {
				cells[y][x].setVisibleNow(true);

				if (!cells[y][x].isPassable() || cells[y][x].isFactory()) {
					cells[y][x].setExplored(true);
				}
			}
		}
	}
}
