#pragma once

#include "Status.h"

class Slow : public Status {
   private:
	int turnsLeft;

   public:
	Slow(int turns = 1);
	void onTurnStart(Robot& target) override;
	void onTurnEnd(Robot& target) override;
	bool isExpired() const override;
	bool blocksMovement() const override;
	bool blocksAbility() const override;
	std::string getName() const override;
	void stack();
	int absorbDamage(int damage) override;
};