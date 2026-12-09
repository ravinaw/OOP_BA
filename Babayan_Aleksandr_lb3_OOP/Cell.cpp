#include "Cell.h"

Cell::Cell(bool value, int res) {
	type = value;
	robot = nullptr;
	resistance = res;
	setResistance(res);
	s = ' ';
}

bool Cell::isPassable() const { return type; }

bool Cell::hasRobot() const {
	if (robot != nullptr) {
		return true;
	}
	return false;
}

Robot* Cell::getRobot() { return robot; }

void Cell::setRobot(Robot* robot) { this->robot = robot; }

void Cell::setFactory() { s = 'F'; }

bool Cell::isFactory() const { return s == 'F'; }

int Cell::getResistance() const { return resistance; }

void Cell::setResistance(int value) {
	if (value < 1) {
		resistance = 1;
	} else if (value > 3) {
		resistance = 3;
	} else {
		resistance = value;
	}
}

bool Cell::getIsExplored() const { return isExplored; }

void Cell::setExplored(bool explored) { isExplored = explored; }

bool Cell::getIsVisibleNow() const { return isVisibleNow; }
void Cell::setVisibleNow(bool visible) { isVisibleNow = visible; }

void Cell::addCellStatus(CellStatusType type) { cellStatuses.push_back(type); }

const std::vector<CellStatusType>& Cell::getCellStatuses() const { return cellStatuses; }

bool Cell::hasStatuses() const { return !cellStatuses.empty(); }

void Cell::removeStatusAt(int index) {
	if (index < 0 || index >= (int)cellStatuses.size()) {
		return;
	}
	cellStatuses.erase(cellStatuses.begin() + index);
}

int Cell::getStatusCount() const { return (int)cellStatuses.size(); }