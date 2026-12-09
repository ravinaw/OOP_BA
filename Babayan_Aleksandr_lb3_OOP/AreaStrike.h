#pragma once
#include "Ability.h"

class AreaStrike : public Ability {
   private:
	int radius;
	int damage;
	int level = 1;

   public:
	AreaStrike(int radius = 1, int damage = 10);
	bool use(Robot& user, const AbilityTarget& target) override;
	int getEnergyCost() const override;
	std::string getName() const override;
	int getLevel() const override;
	void upgrade() override;
};