#include "Heal.h"

#include "Robot.h"
#include "Shield.h"

Heal::Heal(int healAmount) : healAmount(healAmount) {}

bool Heal::use(Robot& user, const AbilityTarget& target) {
	int currentHealth = user.getHealth();
	int maxHealth = user.getMaxHealth();
	if (healAmount + currentHealth > maxHealth) {
		user.setHealth(maxHealth);
		int excess = healAmount - (maxHealth - currentHealth);
		user.addStatus(new Shield(excess));
	} else {
		user.setHealth(currentHealth + healAmount);
	}
	return true;
}

int Heal::getLevel() const { return level; }

void Heal::upgrade() {
	if (level < 3) {
		++level;
		healAmount += 10;
	}
}

int Heal::getEnergyCost() const { return 25; }

std::string Heal::getName() const { return "Heal"; }