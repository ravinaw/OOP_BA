#pragma once

#include "Ability.h"

class Heal : public Ability {
   private:
	int healAmount;
	int level = 1;

   public:
	Heal(int healAmount = 20);
	bool use(Robot& user, const AbilityTarget& target) override;
	int getEnergyCost() const override;
	std::string getName() const override;
	int getLevel() const override;
	void upgrade() override;
};