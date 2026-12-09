#include "RangedStrike.h"

#include <cstdlib>

#include "Burn.h"
#include "Robot.h"

RangedStrike::RangedStrike(int damage, int range) : damage(damage), range(range) {}

bool RangedStrike::use(Robot& user, const AbilityTarget& target) {
	if (target.targetRobot == nullptr) return false;
	if (target.targetRobot == &user) return false;

	int dx = target.targetRobot->getX() - user.getX();
	int dy = target.targetRobot->getY() - user.getY();
	if (std::abs(dx) + std::abs(dy) > range) return false;

	target.targetRobot->takeDamage(damage);
	target.targetRobot->addStatus(new Burn(3, 5));
	return true;
}

int RangedStrike::getLevel() const { return level; }

void RangedStrike::upgrade() {
	if (level < 3) {
		++level;
		damage += 5;
	}
}

int RangedStrike::getEnergyCost() const { return 20; }

std::string RangedStrike::getName() const { return "Ranged Strike"; }