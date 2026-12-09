#include "LevelUpManager.h"

#include "Ability.h"
#include "LevelGenerator.h"

bool LevelUpManager::canLevelUp(const Robot* player) const {
	return player != nullptr && player->canLevelUp();
}

int LevelUpManager::getAbilityCount(const Robot* player) const {
	return player != nullptr ? static_cast<int>(player->getAbilities().size()) : 0;
}

void LevelUpManager::applyLevelUp(Robot* player, int choice, int subChoice,
                                  std::vector<GameEventData>& events) {
	if (player == nullptr) return;
	if (!player->tryLevelUp()) return;

	const std::vector<Ability*>& abilities = player->getAbilities();
	bool added = false;

	if (choice == 1 && abilities.size() < 4) {
		Ability* candidate = LevelGenerator::createAbility(subChoice);
		if (candidate != nullptr) {
			bool alreadyHas = false;
			for (size_t i = 0; i < abilities.size(); i++) {
				if (abilities[i] != nullptr &&
				    abilities[i]->getName() == candidate->getName()) {
					alreadyHas = true;
					break;
				}
			}
			if (!alreadyHas) {
				player->addAbility(candidate);
				events.push_back(
				    GameEventData{GameEvent::AbilityUsed, "learned " + candidate->getName()});
				added = true;
			} else {
				delete candidate;
			}
		}
	}

	if (!added && !abilities.empty()) {
		int idx = (subChoice >= 1 && subChoice <= static_cast<int>(abilities.size()))
		              ? (subChoice - 1)
		              : 0;
		abilities[idx]->upgrade();
		events.push_back(
		    GameEventData{GameEvent::AbilityUsed, "upgraded " + abilities[idx]->getName()});
	}
}