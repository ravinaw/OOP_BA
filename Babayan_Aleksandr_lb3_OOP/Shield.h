#pragma once
#include "Status.h"

class Shield : public Status {
   private:
	int amount;

   public:
	Shield(int amount = 20);
	void onTurnStart(Robot& target) override;
	void onTurnEnd(Robot& target) override;
	bool isExpired() const override;
	bool blocksMovement() const override;
	bool blocksAbility() const override;
	std::string getName() const override;
	int absorbDamage(int damage) override;
	int getAmount() const;
	void addAmount(int extra);
	void stack();
};