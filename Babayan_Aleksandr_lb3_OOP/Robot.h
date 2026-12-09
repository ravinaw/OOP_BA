#pragma once

#include <vector>

class Ability;
class Status;

enum class RobotType { Player = 1, Ally = 2, Enemy = 3 };

class Robot {
   private:
	int health;
	int maxHealth;
	int energy;
	int maxEnergy;
	int exp;
	int upExp;
	int width;
	int height;
	RobotType type;
	const int dmg = 10;
	const int heal = 5;
	int speed;
	int currentSpeed;
	int visionRange;
	std::vector<Status*> statuses;
	std::vector<Ability*> abilities;
	void copyDynamicStateFrom(const Robot& other);
	void removeExpiredStatuses();
   public:
	Robot(int health, int maxHealth, int energy, int maxEnergy, int exp, int upExp, int speed,
	      int width = 0, int height = 0, RobotType type = RobotType::Player, int visionRange = 3);
	~Robot();
	Robot(const Robot& other);
	Robot& operator=(const Robot& other);
	void setHealth(int newHealth);
	void setEnergy(int newEnergy);
	void setExp(int newExp);
	void setCurrentSpeed(int value);
	void setSpeed(int value);
	void setX(int x);
	void setY(int y);
	void setMaxHealth(int value);
	void setMaxEnergy(int value);
	void setUpExp(int value);
	void setVisionRange(int visionRange);
	void interaction(Robot& other);
	void takeDamage(int amount);
	void addStatus(Status* status);
	void updateStatusesStart();
	void updateStatusesEnd();
	bool canMove() const;
	bool canUseAbility() const;
	void notifyAbilityAttempt();
	void addAbility(Ability* ability);
	int getHealth() const;
	int getEnergy() const;
	int getExp() const;
	int getMaxHealth() const;
	int getMaxEnergy() const;
	int getUpExp() const;
	int getX() const;
	int getY() const;
	RobotType getType() const;
	int getSpeed() const;
	int getCurrentSpeed() const;
	int getVisionRange() const;
	bool isDead() const;
	bool tryLevelUp();
	bool canLevelUp() const;
	bool isMaxLevel() const;
	const std::vector<Status*>& getStatuses() const;
	const std::vector<Ability*>& getAbilities() const;
	void clearStatuses();
};