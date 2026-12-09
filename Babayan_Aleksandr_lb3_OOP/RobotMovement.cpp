#include "RobotMovement.h"

#include "Burn.h"
#include "Field.h"
#include "Overload.h"
#include "Robot.h"
#include "Shield.h"
#include "Slow.h"

bool robotMovement::isValidCell(Field& field, int x, int y) {
	if (x < 0 || x >= field.getWidth() || y < 0 || y >= field.getHeight()) {
		return false;
	}
	if (!field.getField()[y][x].isPassable() || field.getField()[y][x].isFactory()) {
		return false;
	}
	return true;
}

bool robotMovement::canPlaceAt(Field& field, int x, int y) {
	if (!isValidCell(field, x, y)) {
		return false;
	}
	if (field.getField()[y][x].hasRobot()) {
		return false;
	}
	return true;
}

Status* robotMovement::createStatusFromType(CellStatusType type) {
	switch (type) {
		case CellStatusType::Slow:
			return new Slow(1);
		case CellStatusType::Overload:
			return new Overload();
		case CellStatusType::Burn:
			return new Burn(3, 5);
		case CellStatusType::Shield:
			return new Shield(20);
	}
	return nullptr;
}

robotMovement::robotMovement() : gen(rd()) {}

bool robotMovement::moveRobot(Robot& robot, Field& field, int dx, int dy) {
	int newY = robot.getY() + dy;
	int newX = robot.getX() + dx;

	if (!isValidCell(field, newX, newY)) {
		return false;
	}

	if (field.getField()[newY][newX].hasRobot()) {
		robot.interaction(*field.getField()[newY][newX].getRobot());
		robot.setCurrentSpeed(0);
		return true;
	}

	if (robot.getCurrentSpeed() < field.getField()[newY][newX].getResistance()) {
		return false;
	}

	field.getField()[robot.getY()][robot.getX()].setRobot(nullptr);
	robot.setY(newY);
	robot.setX(newX);
	field.getField()[newY][newX].setRobot(&robot);

	Cell& newCell = field.getField()[newY][newX];
	if (newCell.hasStatuses()) {
		const std::vector<CellStatusType>& types = newCell.getCellStatuses();
		for (size_t i = 0; i < types.size(); i++) {
			Status* s = createStatusFromType(types[i]);
			if (s != nullptr) {
				robot.addStatus(s);
			}
		}

		std::uniform_int_distribution<int> dist(0, newCell.getStatusCount() - 1);
		int idx = dist(gen);
		newCell.removeStatusAt(idx);
	}

	robot.setCurrentSpeed(robot.getCurrentSpeed() - newCell.getResistance());
	return true;
}

bool robotMovement::placeRobot(Robot& robot, Field& field, int x, int y) {
	if (!canPlaceAt(field, x, y)) {
		return false;
	}

	robot.setX(x);
	robot.setY(y);
	field.getField()[y][x].setRobot(&robot);

	return true;
}

robotMovement::robotMovement(const robotMovement& other) : gen(std::random_device{}()) {}

robotMovement& robotMovement::operator=(const robotMovement& other) {
	if (this != &other) {
		gen.seed(std::random_device{}());
	}
	return *this;
}
