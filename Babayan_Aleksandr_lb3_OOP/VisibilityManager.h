#pragma once

#include <vector>

class Field;
class Robot;

class VisibilityManager {
   private:
	void calculateRobotVision(Field& field, const Robot& robot);

   public:
	void updateVisibility(Field& field, const std::vector<Robot*>& robots);
};