#pragma once
#include <string>

#include "AbilityTarget.h"

class Robot;

class Ability {
   public:
	virtual ~Ability() = default;
	virtual bool use(Robot& user, const AbilityTarget& target) = 0;
	virtual int getEnergyCost() const = 0;
	virtual std::string getName() const = 0;
	virtual void upgrade() = 0;
	virtual int getLevel() const = 0;
};