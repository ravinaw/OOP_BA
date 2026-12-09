#include "Shield.h"

Shield::Shield(int amount) : amount(amount) {}

void Shield::onTurnStart(Robot& target) {}
void Shield::onTurnEnd(Robot& target) {}

bool Shield::isExpired() const { return amount <= 0; }

bool Shield::blocksMovement() const { return false; }
bool Shield::blocksAbility() const { return false; }
std::string Shield::getName() const { return "Shield"; }

int Shield::absorbDamage(int damage) {
	if (amount >= damage) {
		amount -= damage;
		return 0;
	}
	int rest = damage - amount;
	amount = 0;
	return rest;
}

void Shield::stack() { amount += 20; }

int Shield::getAmount() const { return amount; }
void Shield::addAmount(int extra) { amount += extra; }