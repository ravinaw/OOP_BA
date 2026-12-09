#pragma once

#include <ostream>
#include <string>
#include <vector>

#include "Cell.h"
#include "Field.h"
#include "Robot.h"

enum class DisplayMode { Standard, Enemies, Walls, StatusCells };

class Map {
   private:
	DisplayMode mode = DisplayMode::Standard;

   public:
	void printMap(std::ostream& out, Field& gamefield);
	void printResistanceMap(std::ostream& out, Field& gamefield);
	void robotStats(std::ostream& out, Robot& robot);
	void allRobotsStats(std::ostream& out, std::vector<Robot*>& robots);
	void cycleMode();
	std::string getModeName() const;
};