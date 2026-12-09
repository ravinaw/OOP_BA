#include "Overload.h"

Overload::Overload() : consumed(false) {}

void Overload::onTurnStart(Robot& target) {}

void Overload::onTurnEnd(Robot& target) {}

bool Overload::isExpired() const {
	if (consumed == true) {
		return true;
	}
	return false;
}

bool Overload::blocksMovement() const { return false; }

bool Overload::blocksAbility() const {
	if (!consumed) {
		return true;
	}
	return false;
}

std::string Overload::getName() const { return "Overload"; }

void Overload::consume() { consumed = true; }

int Overload::absorbDamage(int damage) { return damage; }