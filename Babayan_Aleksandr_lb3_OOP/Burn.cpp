#include "Burn.h"

#include "Robot.h"

Burn::Burn(int turns, int damage) : turnsLeft(turns), damagePerTurn(damage) {}

void Burn::onTurnStart(Robot& target) { target.takeDamage(damagePerTurn); }

void Burn::onTurnEnd(Robot& target) { --turnsLeft; }

bool Burn::isExpired() const {
	if (turnsLeft <= 0) {
		return true;
	}
	return false;
}

bool Burn::blocksMovement() const { return false; }

bool Burn::blocksAbility() const { return false; }

std::string Burn::getName() const { return "Burn"; }

void Burn::stack() { ++turnsLeft; }

int Burn::absorbDamage(int damage) { return damage; }