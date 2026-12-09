#pragma once

#include "Status.h"

class Overload : public Status {
   private:
	bool consumed;

   public:
	Overload();
	void onTurnStart(Robot& target) override;
	void onTurnEnd(Robot& target) override;
	bool isExpired() const override;
	bool blocksMovement() const override;
	bool blocksAbility() const override;
	std::string getName() const override;
	void consume();
	int absorbDamage(int damage) override;
};