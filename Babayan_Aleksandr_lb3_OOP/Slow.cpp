#include "Slow.h"

#include "Robot.h"

Slow::Slow(int turns) : turnsLeft(turns) {}

void Slow::onTurnStart(Robot& target) {}

void Slow::onTurnEnd(Robot& target) { --turnsLeft; }

bool Slow::isExpired() const {
	if (turnsLeft <= 0) {
		return true;
	}
	return false;
}

bool Slow::blocksMovement() const {
	if (turnsLeft >= 1) {
		return true;
	}
	return false;
}

bool Slow::blocksAbility() const { return false; }

std::string Slow::getName() const { return "Slow"; }

void Slow::stack() { ++turnsLeft; }

int Slow::absorbDamage(int damage) { return damage; }