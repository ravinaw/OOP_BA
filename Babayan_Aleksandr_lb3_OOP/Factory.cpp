#include "Factory.h"

#include <random>

#include "Field.h"
#include "Robot.h"

Factory::Factory() : gen(std::random_device{}()) {}

Factory::Factory(const Factory& other)
    : x1(other.x1),
      y1(other.y1),
      x2(other.x2),
      y2(other.y2),
      x3(other.x3),
      y3(other.y3),
      x4(other.x4),
      y4(other.y4),
      gen(std::random_device{}()) {}

Factory& Factory::operator=(const Factory& other) {
	if (this == &other) return *this;
	x1 = other.x1;
	y1 = other.y1;
	x2 = other.x2;
	y2 = other.y2;
	x3 = other.x3;
	y3 = other.y3;
	x4 = other.x4;
	y4 = other.y4;
	return *this;
}

void Factory::createFactory(int x, int y, Field& field) {
	x1 = x;
	y1 = y;
	x2 = x + 1;
	y2 = y;
	x3 = x1;
	y3 = y1 + 1;
	x4 = x3 + 1;
	y4 = y3;

	field.getField()[y1][x1].setFactory();
	field.getField()[y2][x2].setFactory();
	field.getField()[y3][x3].setFactory();
	field.getField()[y4][x4].setFactory();
}

void Factory::factoryCycle(Field& field, std::vector<Robot*>& robots) {
	if (y4 + 1 >= field.getHeight()) return;
	if (!field.getField()[y4 + 1][x4].hasRobot()) {
		int speed = std::uniform_int_distribution<int>(1, 4)(gen);
		Robot* robot = new Robot(100, 100, 50, 50, 0, 50, speed, x4, y4 + 1, RobotType::Enemy, 3);
		field.placeRobot(*robot, x4, y4 + 1);
		robots.push_back(robot);
	}
}