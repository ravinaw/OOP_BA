#pragma once
#include "Ability.h"

class Teleport : public Ability {
   private:
	int range;
	int level;

   public:
	Teleport(int range = 5, int level = 1);
	bool use(Robot& user, const AbilityTarget& target) override;
	int getEnergyCost() const override;
	std::string getName() const override;
	int getLevel() const override;
	void upgrade() override;
};