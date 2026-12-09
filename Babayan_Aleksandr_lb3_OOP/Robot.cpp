#include "Robot.h"

#include "Ability.h"
#include "AreaStrike.h"
#include "Burn.h"
#include "Heal.h"
#include "Overload.h"
#include "RangedStrike.h"
#include "Shield.h"
#include "Slow.h"
#include "Status.h"
#include "Teleport.h"

Robot::Robot(int health, int maxHealth, int energy, int maxEnergy, int exp, int upExp, int speed,
             int width, int height, RobotType type, int visionRange) {
	if (maxHealth < 1) {
		maxHealth = 1;
	}
	if (maxEnergy < 1) {
		maxEnergy = 1;
	}
	if (upExp < 1) {
		upExp = 1;
	}
	this->maxHealth = maxHealth;
	this->maxEnergy = maxEnergy;
	this->upExp = upExp;

	setHealth(health);
	setEnergy(energy);
	setExp(exp);
	setSpeed(speed);
	setCurrentSpeed(speed);
	setVisionRange(visionRange);

	this->width = width;
	this->height = height;
	this->type = type;
}

Robot::~Robot() {
	for (Status* s : statuses) {
		delete s;
	}
	for (Ability* a : abilities) {
		delete a;
	}
}

void Robot::setHealth(int newHealth) {
	if (newHealth < 0) {
		newHealth = 0;
	}
	if (newHealth > maxHealth) {
		newHealth = maxHealth;
	}
	health = newHealth;
}

void Robot::setEnergy(int newEnergy) {
	if (newEnergy < 0) {
		newEnergy = 0;
	}
	if (newEnergy > maxEnergy) {
		newEnergy = maxEnergy;
	}
	energy = newEnergy;
}

void Robot::setExp(int newExp) {
	if (newExp < 0) {
		newExp = 0;
	}
	exp = newExp;
}

void Robot::setMaxHealth(int value) {
	maxHealth = value > 0 ? value : 1;
	if (health > maxHealth) health = maxHealth;
}

void Robot::setMaxEnergy(int value) {
	maxEnergy = value > 0 ? value : 1;
	if (energy > maxEnergy) energy = maxEnergy;
}

void Robot::setUpExp(int value) { upExp = value > 0 ? value : 1; }

int Robot::getHealth() const { return health; }

int Robot::getEnergy() const { return energy; }

int Robot::getExp() const { return exp; }

int Robot::getMaxHealth() const { return maxHealth; }

int Robot::getMaxEnergy() const { return maxEnergy; }

int Robot::getUpExp() const { return upExp; }

int Robot::getX() const { return width; }

int Robot::getY() const { return height; }

RobotType Robot::getType() const { return type; }

int Robot::getSpeed() const { return speed; }

int Robot::getCurrentSpeed() const { return currentSpeed; }

void Robot::setCurrentSpeed(int value) { currentSpeed = value >= 0 ? value : 0; }

void Robot::setSpeed(int value) { speed = value > 0 ? value : 1; }

void Robot::setX(int value) { width = value; }

void Robot::setY(int value) { height = value; }

void Robot::setVisionRange(int value) { visionRange = value >= 0 ? value : 0; }

int Robot::getVisionRange() const { return visionRange; }

bool Robot::isDead() const { return getHealth() == 0; }

bool Robot::tryLevelUp() {
	if (maxHealth >= 250) {
		return false;
	}
	if (exp < upExp) {
		return false;
	}
	exp -= upExp;
	setMaxHealth(maxHealth + 10);
	setMaxEnergy(maxEnergy + 10);
	setUpExp(upExp + 25);
	return true;
}

bool Robot::canLevelUp() const { return maxHealth < 250 && exp >= upExp; }

bool Robot::isMaxLevel() const { return maxHealth >= 250; }

const std::vector<Status*>& Robot::getStatuses() const { return statuses; }

void Robot::addAbility(Ability* ability) {
	if (abilities.size() >= 4) return;
	abilities.push_back(ability);
}

const std::vector<Ability*>& Robot::getAbilities() const { return abilities; }

void Robot::interaction(Robot& other) {
	auto applyHeal = [](Robot& target, int amount) {
		int currentHealth = target.getHealth();
		int maxHealth = target.getMaxHealth();
		if (currentHealth + amount > maxHealth) {
			target.setHealth(maxHealth);
			int excess = amount - (maxHealth - currentHealth);
			target.addStatus(new Shield(excess));
		} else {
			target.setHealth(currentHealth + amount);
		}
	};

	if ((type == RobotType::Player || type == RobotType::Ally) &&
	    (other.getType() == RobotType::Player || other.getType() == RobotType::Ally)) {
		applyHeal(other, heal);
	} else if ((type == RobotType::Player || type == RobotType::Ally) &&
	           other.getType() == RobotType::Enemy) {
		other.takeDamage(dmg);
	} else if (type == RobotType::Enemy &&
	           (other.getType() == RobotType::Player || other.getType() == RobotType::Ally)) {
		other.takeDamage(dmg);
	} else {
		applyHeal(other, heal);
	}
}

void Robot::takeDamage(int amount) {
	if (amount <= 0) {
		return;
	}

	for (size_t i = 0; i < statuses.size(); i++) {
		amount = statuses[i]->absorbDamage(amount);
		if (amount <= 0) {
			break;
		}
	}

	setHealth(getHealth() - amount);
}

void Robot::addStatus(Status* status) {
	if (status == nullptr) return;
	for (auto& existing : statuses) {
		if (existing->getName() == status->getName()) {
			Slow* slow = dynamic_cast<Slow*>(existing);
			if (slow) {
				slow->stack();
				delete status;
				return;
			}

			Burn* burn = dynamic_cast<Burn*>(existing);
			if (burn) {
				burn->stack();
				delete status;
				return;
			}

			Overload* overload = dynamic_cast<Overload*>(existing);
			if (overload) {
				delete status;
				return;
			}

			Shield* shield = dynamic_cast<Shield*>(existing);
			if (shield) {
				Shield* newShield = dynamic_cast<Shield*>(status);
				if (newShield != nullptr) {
					shield->addAmount(newShield->getAmount());
				}
				delete status;
				return;
			}
		}
	}

	statuses.push_back(status);
}

void Robot::removeExpiredStatuses() {
	for (size_t i = 0; i < statuses.size();) {
		if (statuses[i]->isExpired()) {
			delete statuses[i];
			statuses.erase(statuses.begin() + i);
		} else {
			i++;
		}
	}
}

void Robot::updateStatusesStart() {
	for (size_t i = 0; i < statuses.size(); i++) {
		statuses[i]->onTurnStart(*this);
	}
	removeExpiredStatuses();
}

void Robot::updateStatusesEnd() {
	for (size_t i = 0; i < statuses.size(); i++) {
		statuses[i]->onTurnEnd(*this);
	}
	removeExpiredStatuses();
}

bool Robot::canMove() const {
	for (size_t i = 0; i < statuses.size(); i++) {
		if (statuses[i]->blocksMovement()) {
			return false;
		}
	}
	return true;
}

bool Robot::canUseAbility() const {
	for (size_t i = 0; i < statuses.size(); i++) {
		if (statuses[i]->blocksAbility()) {
			return false;
		}
	}
	return true;
}

void Robot::notifyAbilityAttempt() {
	for (size_t i = 0; i < statuses.size(); i++) {
		Overload* overload = dynamic_cast<Overload*>(statuses[i]);
		if (overload != nullptr) {
			overload->consume();
		}
	}
}

void Robot::clearStatuses() {
	for (Status* s : statuses) {
		delete s;
	}
	statuses.clear();
}

void Robot::copyDynamicStateFrom(const Robot& other) {
	for (Status* s : statuses) delete s;
	statuses.clear();
	for (Ability* a : abilities) delete a;
	abilities.clear();

	for (Status* s : other.statuses) {
		if (s == nullptr) continue;
		if (s->getName() == "Slow") {
			statuses.push_back(new Slow(s->isExpired() ? 0 : 1));
		} else if (s->getName() == "Burn") {
			statuses.push_back(new Burn(3, 5));
		} else if (s->getName() == "Overload") {
			Overload* ov = new Overload();
			if (s->isExpired()) ov->consume();
			statuses.push_back(ov);
		} else if (s->getName() == "Shield") {
			Shield* sh = dynamic_cast<Shield*>(s);
			statuses.push_back(new Shield(sh ? sh->getAmount() : 0));
		}
	}

	for (Ability* a : other.abilities) {
		if (a == nullptr) continue;
		Ability* copy = nullptr;
		if (a->getName() == "Heal") {
			copy = new Heal();
		} else if (a->getName() == "Teleport") {
			copy = new Teleport();
		} else if (a->getName() == "Ranged Strike" || a->getName() == "RangedStrike") {
			copy = new RangedStrike();
		} else if (a->getName() == "Area Strike" || a->getName() == "AreaStrike") {
			copy = new AreaStrike();
		}
		if (copy != nullptr) {
			for (int i = 1; i < a->getLevel(); ++i) {
				copy->upgrade();
			}
			abilities.push_back(copy);
		}
	}
}

Robot::Robot(const Robot& other)
    : health(other.health),
      maxHealth(other.maxHealth),
      energy(other.energy),
      maxEnergy(other.maxEnergy),
      exp(other.exp),
      upExp(other.upExp),
      width(other.width),
      height(other.height),
      type(other.type),
      speed(other.speed),
      currentSpeed(other.currentSpeed),
      visionRange(other.visionRange) {
	copyDynamicStateFrom(other);
}

Robot& Robot::operator=(const Robot& other) {
	if (this == &other) return *this;

	health = other.health;
	maxHealth = other.maxHealth;
	energy = other.energy;
	maxEnergy = other.maxEnergy;
	exp = other.exp;
	upExp = other.upExp;
	width = other.width;
	height = other.height;
	type = other.type;
	speed = other.speed;
	currentSpeed = other.currentSpeed;
	visionRange = other.visionRange;

	copyDynamicStateFrom(other);
	return *this;
}