#pragma once

#include <random>
#include <string>
#include <vector>

#include "Ability.h"
#include "AbilityTarget.h"
#include "Cell.h"
#include "Factory.h"
#include "Field.h"
#include "LevelGenerator.h"
#include "LevelUpManager.h"
#include "Robot.h"
#include "SavedGameState.h"
#include "Types.h"
#include "VisibilityManager.h"

template <typename LevelGeneratorType, int MaxLevels = 5>
class Game {
   private:
	std::mt19937 gen;
	std::vector<Robot*> robots;
	Field* field = nullptr;
	LevelGeneratorType generator;
	VisibilityManager visibilityManager;
	LevelUpManager levelUpManager;

	int currentLevel = 1;
	int step = 0;
	const int recoveryAmount = 15;
	int iter = 30;
	int playerAbilityChoice = 1;
	int gameMode = 2;

	bool returnToMenu = false;
	bool gameOver = false;

	void clearState() {
		for (size_t i = 0; i < robots.size(); i++) {
			delete robots[i];
		}
		robots.clear();
		delete field;
		field = nullptr;
	}

	Robot* findPlayer() const {
		for (size_t i = 0; i < robots.size(); i++) {
			if (robots[i] != nullptr && robots[i]->getType() == RobotType::Player &&
			    !robots[i]->isDead()) {
				return robots[i];
			}
		}
		return nullptr;
	}

	bool hasAliveEnemies() const {
		for (size_t i = 0; i < robots.size(); i++) {
			if (robots[i] != nullptr && robots[i]->getType() == RobotType::Enemy &&
			    !robots[i]->isDead()) {
				return true;
			}
		}
		return false;
	}

	void refreshVisibility() {
		if (field == nullptr) return;
		std::vector<Robot*> playerRobots;
		Robot* p = findPlayer();
		if (p != nullptr) {
			playerRobots.push_back(p);
		}
		visibilityManager.updateVisibility(*field, playerRobots);
	}

	void preparePlayerForNextLevel(Robot* player) {
		if (player == nullptr) return;
		player->clearStatuses();
		player->setEnergy(player->getMaxEnergy());
		player->setCurrentSpeed(player->getSpeed());
	}

	bool advanceToNextLevel(std::vector<GameEventData>& events) {
		if (MaxLevels > 0 && currentLevel >= MaxLevels) {
			return false;
		}
		if (!generator.hasNextLevel(currentLevel)) {
			return false;
		}

		Robot* oldPlayer = findPlayer();
		Robot* carriedPlayer = (oldPlayer != nullptr) ? new Robot(*oldPlayer) : nullptr;
		if (carriedPlayer != nullptr) {
			preparePlayerForNextLevel(carriedPlayer);
		}

		std::vector<Robot*> nextRobots;
		Field* nextField =
		    generator.generateLevel(currentLevel + 1, nextRobots, playerAbilityChoice);
		if (nextField == nullptr) {
			delete carriedPlayer;
			return false;
		}

		if (carriedPlayer != nullptr) {
			for (size_t i = 0; i < nextRobots.size(); i++) {
				if (nextRobots[i] != nullptr && nextRobots[i]->getType() == RobotType::Player) {
					int nx = nextRobots[i]->getX();
					int ny = nextRobots[i]->getY();
					if (nx >= 0 && nx < nextField->getWidth() && ny >= 0 &&
					    ny < nextField->getHeight()) {
						nextField->getField()[ny][nx].setRobot(nullptr);
						delete nextRobots[i];
						carriedPlayer->setX(nx);
						carriedPlayer->setY(ny);
						nextField->placeRobot(*carriedPlayer, nx, ny);
						nextRobots[i] = carriedPlayer;
						carriedPlayer = nullptr;
						break;
					}
				}
			}
			delete carriedPlayer;
		}

		clearState();
		currentLevel++;
		step = 0;
		field = nextField;
		robots = nextRobots;
		events.push_back(GameEventData{GameEvent::LevelUp, std::to_string(currentLevel)});
		return true;
	}

	bool useAbility(Robot* user, const std::string& abilityName, const AbilityTarget& targetParams,
	                std::vector<GameEventData>& events, bool emitEvents = true) {
		if (field == nullptr || user == nullptr) return false;

		const std::vector<Ability*>& abilities = user->getAbilities();
		Ability* ability = nullptr;
		for (size_t i = 0; i < abilities.size(); i++) {
			if (abilities[i]->getName() == abilityName) {
				ability = abilities[i];
				break;
			}
		}

		if (ability == nullptr) {
			if (emitEvents)
				events.push_back(GameEventData{GameEvent::AbilityBlocked, "not learned"});
			return false;
		}

		if (!user->canUseAbility()) {
			if (emitEvents)
				events.push_back(GameEventData{GameEvent::AbilityBlocked, "overloaded"});
			user->notifyAbilityAttempt();
			return false;
		}

		int cost = ability->getEnergyCost();
		if (user->getEnergy() < cost) {
			if (emitEvents) events.push_back(GameEventData{GameEvent::EmptyEnergy, ""});
			return false;
		}

		AbilityTarget target = targetParams;
		target.field = field;
		if (!ability->use(*user, target)) {
			if (emitEvents) events.push_back(GameEventData{GameEvent::AbilityBlocked, "failed"});
			return false;
		}

		user->setEnergy(user->getEnergy() - cost);
		if (emitEvents) {
			events.push_back(GameEventData{GameEvent::AbilityUsed, ability->getName()});
			refreshVisibility();
		}
		return true;
	}

	void runNonPlayerRobots(std::vector<GameEventData>& events) {
		if (field == nullptr) return;

		for (size_t i = 0; i < robots.size(); i++) {
			Robot* r = robots[i];
			if (r == nullptr) continue;

			if (r->isDead()) {
				int rx = r->getX();
				int ry = r->getY();
				if (rx >= 0 && ry >= 0 && rx < field->getWidth() && ry < field->getHeight()) {
					field->getField()[ry][rx].setRobot(nullptr);
					r->setX(-1);
					r->setY(-1);

					if (r->getType() == RobotType::Enemy) {
						Robot* p = findPlayer();
						if (p != nullptr) {
							p->setExp(p->getExp() + 10);
							events.push_back(GameEventData{GameEvent::EnemyKilled, ""});
						}
					}
				}
				continue;
			}

			if (r->getType() != RobotType::Player) {
				if (!r->canMove()) {
					r->setCurrentSpeed(0);
					r->setCurrentSpeed(r->getSpeed());
					continue;
				}

				if (!r->getAbilities().empty() && r->canUseAbility()) {
					Ability* ab = r->getAbilities()[0];
					if (ab != nullptr && r->getEnergy() >= ab->getEnergyCost() &&
					    std::bernoulli_distribution(0.3)(gen)) {
						AbilityTarget t;
						t.field = field;
						if (ab->getName() == "Heal") {
							useAbility(r, "Heal", t, events, false);
						} else if (ab->getName() == "Teleport") {
							for (int attempt = 0; attempt < 20; attempt++) {
								int tx = r->getX() + std::uniform_int_distribution<int>(-5, 5)(gen);
								int ty = r->getY() + std::uniform_int_distribution<int>(-5, 5)(gen);
								if (tx < 0 || ty < 0 || tx >= field->getWidth() ||
								    ty >= field->getHeight())
									continue;
								t.x = tx;
								t.y = ty;
								if (useAbility(r, "Teleport", t, events, false)) {
									break;
								}
							}
						}
					}
				}

				while (r->getCurrentSpeed() > 0) {
					int dx = std::uniform_int_distribution<int>(-1, 1)(gen);
					int dy =
					    (dx == -1 || dx == 1) ? 0 : std::uniform_int_distribution<int>(-1, 1)(gen);
					if (!field->moveRobot(*r, dx, dy)) {
						break;
					}
				}
				r->setCurrentSpeed(r->getSpeed());
			}
		}
	}

	void finishTurnAndCheckState(std::vector<GameEventData>& events) {
		if (field == nullptr) return;

		runNonPlayerRobots(events);

		for (size_t i = 0; i < robots.size(); i++) {
			if (robots[i] != nullptr && !robots[i]->isDead()) {
				robots[i]->updateStatusesEnd();
			}
		}

		step++;
		if (step % iter == 0) {
			field->getFactory().factoryCycle(*field, robots);
		}

		for (size_t i = 0; i < robots.size(); i++) {
			if (robots[i] != nullptr && !robots[i]->isDead()) {
				robots[i]->setEnergy(robots[i]->getEnergy() + recoveryAmount);
			}
		}

		Robot* pAfter = findPlayer();
		if (pAfter == nullptr) {
			events.push_back(GameEventData{GameEvent::Defeat, ""});
			gameOver = true;
			return;
		}
		pAfter->setExp(pAfter->getExp() + 5);

		if (!hasAliveEnemies()) {
			if (!advanceToNextLevel(events)) {
				events.push_back(GameEventData{GameEvent::Victory, ""});
				gameOver = true;
				return;
			}
		}

		startTurnPhase(events);
	}

	void startTurnPhase(std::vector<GameEventData>& events) {
		if (field == nullptr) return;

		for (size_t i = 0; i < robots.size(); i++) {
			if (robots[i] != nullptr && !robots[i]->isDead()) {
				robots[i]->updateStatusesStart();
			}
		}

		refreshVisibility();

		Robot* player = findPlayer();
		if (player == nullptr) {
			events.push_back(GameEventData{GameEvent::Defeat, ""});
			gameOver = true;
			return;
		}

		if (!player->canMove()) {
			events.push_back(GameEventData{GameEvent::Slowed, ""});
			player->setCurrentSpeed(0);
			player->setCurrentSpeed(player->getSpeed());
			finishTurnAndCheckState(events);
		}
	}

   public:
	bool canPlayerAct() const {
		Robot* p = findPlayer();
		return p != nullptr && p->canMove();
	}

	explicit Game(int factoryIter = 30,
	              const LevelGeneratorType& genStrategy = LevelGeneratorType(), int modeCode = 2)
	    : generator(genStrategy), iter(factoryIter > 0 ? factoryIter : 30), gameMode(modeCode) {
		std::random_device rd;
		gen = std::mt19937(rd());
	}

	~Game() { clearState(); }

	void setMode(int modeCode) {
		if (modeCode >= 1 && modeCode <= 3) {
			gameMode = modeCode;
		}
	}

	int getMode() const { return gameMode; }

	bool startNewGame(int abilityChoice, std::vector<GameEventData>& events, int initialLevel = 1) {
		clearState();
		int clampedLevel = (initialLevel > 0) ? initialLevel : 1;
		if (MaxLevels > 0 && clampedLevel > MaxLevels) {
			clampedLevel = MaxLevels;
		}
		currentLevel = clampedLevel;
		step = 0;
		returnToMenu = false;
		gameOver = false;
		playerAbilityChoice = abilityChoice;

		field = generator.generateLevel(currentLevel, robots, playerAbilityChoice);
		if (field == nullptr || findPlayer() == nullptr) {
			clearState();
			gameOver = true;
			return false;
		}

		startTurnPhase(events);
		return !gameOver;
	}

	bool loadFromSnapshot(const SavedGameState& loaded, const std::string& label,
	                      std::vector<GameEventData>& events) {
		if (!applySnapshot(loaded)) {
			events.push_back(GameEventData{GameEvent::LoadFailed, "invalid state"});
			return false;
		}
		returnToMenu = false;
		gameOver = false;
		events.push_back(GameEventData{GameEvent::LoadSuccess, label});
		return true;
	}

	bool canLevelUp() const { return levelUpManager.canLevelUp(findPlayer()); }

	int getPlayerAbilityCount() const { return levelUpManager.getAbilityCount(findPlayer()); }

	void applyLevelUp(int choice, int subChoice, std::vector<GameEventData>& events) {
		levelUpManager.applyLevelUp(findPlayer(), choice, subChoice, events);
	}

	void executeCommand(Command cmd, const AbilityTarget& targetParams,
	                    std::vector<GameEventData>& events) {
		if (gameOver || returnToMenu || field == nullptr) return;

		if (cmd == Command::Menu) {
			returnToMenu = true;
			return;
		}
		if (cmd == Command::Quit) {
			gameOver = true;
			return;
		}

		Robot* player = findPlayer();
		if (player == nullptr) {
			events.push_back(GameEventData{GameEvent::Defeat, ""});
			gameOver = true;
			return;
		}

		if (cmd == Command::Skip) {
			player->setCurrentSpeed(0);
			player->setCurrentSpeed(player->getSpeed());
			finishTurnAndCheckState(events);
			return;
		}

		if (cmd == Command::UseHeal) {
			useAbility(player, "Heal", targetParams, events, true);
			return;
		}
		if (cmd == Command::UseTeleport) {
			useAbility(player, "Teleport", targetParams, events, true);
			return;
		}
		if (cmd == Command::UseRangedStrike) {
			useAbility(player, "Ranged Strike", targetParams, events, true);
			return;
		}
		if (cmd == Command::UseAreaStrike) {
			useAbility(player, "Area Strike", targetParams, events, true);
			return;
		}

		int dx = 0, dy = 0;
		if (cmd == Command::MoveUp)
			dy = -1;
		else if (cmd == Command::MoveDown)
			dy = 1;
		else if (cmd == Command::MoveLeft)
			dx = -1;
		else if (cmd == Command::MoveRight)
			dx = 1;
		else {
			events.push_back(GameEventData{GameEvent::InvalidCommand, ""});
			return;
		}

		if (!field->moveRobot(*player, dx, dy)) {
			events.push_back(GameEventData{GameEvent::MoveFailed, ""});
			return;
		}

		refreshVisibility();
		if (player->getCurrentSpeed() <= 0) {
			player->setCurrentSpeed(player->getSpeed());
			finishTurnAndCheckState(events);
		}
	}

	bool isGameOver() const { return gameOver; }
	bool wantsMenu() const { return returnToMenu; }
	int getLevel() const { return currentLevel; }
	int getStep() const { return step; }
	Field* getField() { return field; }
	std::vector<Robot*>& getRobots() { return robots; }

	SavedGameState makeSnapshot() const {
		SavedGameState snap;
		snap.level = currentLevel;
		snap.step = step;
		snap.factoryStep = iter;
		snap.mode = gameMode;
		if (field != nullptr) {
			snap.field = *field;
		}
		for (size_t i = 0; i < robots.size(); i++) {
			if (robots[i] != nullptr && !robots[i]->isDead()) {
				snap.robots.push_back(new Robot(*robots[i]));
			}
		}
		return snap;
	}

	bool applySnapshot(const SavedGameState& loaded) {
		if (!loaded.isValid()) {
			return false;
		}

		clearState();
		currentLevel = loaded.level;
		step = loaded.step;
		iter = loaded.factoryStep;
		gameMode = loaded.mode;
		field = new Field(loaded.field);

		std::vector<std::vector<Cell>>& grid = field->getField();
		for (int y = 0; y < field->getHeight(); y++) {
			for (int x = 0; x < field->getWidth(); x++) {
				grid[y][x].setRobot(nullptr);
			}
		}

		for (size_t i = 0; i < loaded.robots.size(); i++) {
			if (loaded.robots[i] != nullptr) {
				Robot* copyR = new Robot(*loaded.robots[i]);
				field->placeRobot(*copyR, copyR->getX(), copyR->getY());
				robots.push_back(copyR);
			}
		}
		refreshVisibility();
		return true;
	}
};
