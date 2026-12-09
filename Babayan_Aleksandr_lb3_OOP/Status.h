#pragma once

#include <string>

class Robot;

class Status {
   public:
	virtual ~Status() = default;
	virtual void onTurnStart(Robot& target) = 0;
	virtual void onTurnEnd(Robot& target) = 0;
	virtual bool isExpired() const = 0;
	virtual bool blocksMovement() const = 0;
	virtual bool blocksAbility() const = 0;
	virtual std::string getName() const = 0;
	virtual int absorbDamage(int damage) = 0;
};