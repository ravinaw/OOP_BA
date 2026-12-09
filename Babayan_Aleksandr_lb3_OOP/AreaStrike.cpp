#include "AreaStrike.h"

#include <cstdlib>

#include "Cell.h"
#include "Field.h"
#include "Overload.h"
#include "Robot.h"

AreaStrike::AreaStrike(int radius, int damage) : radius(radius), damage(damage) {}

bool AreaStrike::use(Robot& user, const AbilityTarget& target) {
	if (target.field == nullptr) {
		return false;
	}

	Field& field = *target.field;
	int userX = user.getX();
	int userY = user.getY();

	for (int dy = -radius; dy <= radius; dy++) {
		int maxDx = radius - std::abs(dy);
		for (int dx = -maxDx; dx <= maxDx; dx++) {
			if (dx == 0 && dy == 0) {
				continue;
			}
			int checkX = userX + dx;
			int checkY = userY + dy;
			if (checkX < 0 || checkX >= field.getWidth() || checkY < 0 ||
			    checkY >= field.getHeight()) {
				continue;
			}
			Cell& cell = field.getField()[checkY][checkX];
			if (cell.hasRobot() && cell.getRobot()->getType() != RobotType::Ally) {
				cell.getRobot()->takeDamage(damage);
				cell.getRobot()->addStatus(new Overload());
			}
		}
	}
	return true;
}

int AreaStrike::getLevel() const { return level; }

void AreaStrike::upgrade() {
	if (level < 3) {
		++level;
		++radius;
	}
}

int AreaStrike::getEnergyCost() const { return 15; }

std::string AreaStrike::getName() const { return "Area Strike"; }