#pragma once

#include <random>
#include <vector>

#include "Cell.h"
#include "Robot.h"
#include "Status.h"

class Field;
class Factory;

class robotMovement {
   private:
	bool isValidCell(Field& field, int x, int y);
	bool canPlaceAt(Field& field, int x, int y);
	Status* createStatusFromType(CellStatusType type);
	std::random_device rd;
	std::mt19937 gen;

   public:
	robotMovement();
	bool placeRobot(Robot& robot, Field& field, int x, int y);
	bool moveRobot(Robot& robot, Field& field, int dx, int dy);
	robotMovement(const robotMovement& other);
	robotMovement& operator=(const robotMovement& other);
};