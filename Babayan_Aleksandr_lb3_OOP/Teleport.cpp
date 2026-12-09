#include "Teleport.h"

#include <cstdlib>

#include "Cell.h"
#include "Field.h"
#include "Robot.h"

Teleport::Teleport(int range, int level) : range(range), level(level) {}

bool Teleport::use(Robot& user, const AbilityTarget& target) {
	if (target.field == nullptr) return false;
	Field& field = *target.field;
	if (target.x < 0 || target.y < 0) return false;
	if (target.x >= field.getWidth() || target.y >= field.getHeight()) return false;

	int dx = target.x - user.getX();
	int dy = target.y - user.getY();
	if (std::abs(dx) + std::abs(dy) > range) {
		return false;
	}

	int oldX = user.getX();
	int oldY = user.getY();
	if (!field.placeRobot(user, target.x, target.y)) {
		return false;
	}
	field.getField()[oldY][oldX].setRobot(nullptr);
	return true;
}

int Teleport::getEnergyCost() const {
	switch (level) {
		case 1:
			return 35;
		case 2:
			return 30;
		case 3:
			return 25;
	}
	return 35;
}

int Teleport::getLevel() const { return level; }

void Teleport::upgrade() {
	if (level < 3) {
		++level;
	}
}

std::string Teleport::getName() const { return "Teleport"; }