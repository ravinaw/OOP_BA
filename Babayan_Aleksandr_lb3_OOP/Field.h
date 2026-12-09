#pragma once

#include <vector>

#include "Cell.h"
#include "Factory.h"
#include "RobotMovement.h"

class Field {
   private:
	int width, height;
	std::vector<std::vector<Cell>> field;
	Factory factory;
	robotMovement movement;

   public:
	Field(int width, int height);
	std::vector<std::vector<Cell>>& getField();
	const std::vector<std::vector<Cell>>& getField() const;
	Factory& getFactory();
	int getHeight() const;
	int getWidth() const;
	bool moveRobot(Robot& robot, int dx, int dy);
	bool placeRobot(Robot& robot, int x, int y);
};