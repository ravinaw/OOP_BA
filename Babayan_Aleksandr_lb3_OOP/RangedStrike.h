#pragma once

#include "Ability.h"

class RangedStrike : public Ability {
   private:
	int damage;
	int range;
	int level = 1;

   public:
	RangedStrike(int damage = 10, int range = 3);
	bool use(Robot& user, const AbilityTarget& target) override;
	int getEnergyCost() const override;
	std::string getName() const override;
	void upgrade() override;
	int getLevel() const override;
};