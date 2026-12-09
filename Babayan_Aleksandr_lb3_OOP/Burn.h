#pragma once

#include "Status.h"

class Burn : public Status {
   private:
	int turnsLeft;
	int damagePerTurn;

   public:
	Burn(int turns = 3, int damage = 5);
	void onTurnStart(Robot& target) override;
	void onTurnEnd(Robot& target) override;
	bool isExpired() const override;
	bool blocksMovement() const override;
	bool blocksAbility() const override;
	std::string getName() const override;
	void stack();
	int absorbDamage(int damage) override;
};