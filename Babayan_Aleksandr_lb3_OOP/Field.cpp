#include "Field.h"

#include "Factory.h"
#include "Robot.h"

Field::Field(int width, int height) {
	if (width > 100) {
		width = 100;
	}
	if (height > 100) {
		height = 100;
	}
	if (width < 1) {
		width = 1;
	}
	if (height < 1) {
		height = 1;
	}
	this->width = width;
	this->height = height;
	field.assign(height, std::vector<Cell>(width));
}

std::vector<std::vector<Cell>>& Field::getField() { return field; }

const std::vector<std::vector<Cell>>& Field::getField() const {
	return const_cast<Field*>(this)->getField();
}

Factory& Field::getFactory() { return factory; }

int Field::getHeight() const { return height; }

int Field::getWidth() const { return width; }
bool Field::moveRobot(Robot& robot, int dx, int dy) {
	return movement.moveRobot(robot, *this, dx, dy);
}

bool Field::placeRobot(Robot& robot, int x, int y) {
	return movement.placeRobot(robot, *this, x, y);
}