#include "App.h"

#include <iostream>

#include "EndlessLevelGenerator.h"
#include "FixedLevelGenerator.h"
#include "RandomLevelGenerator.h"
#include "SaveManager.h"

App::App(const std::string& controlsFile, int factoryStep)
    : input(std::cin, controlsFile),
      mapView(),
      output(std::cout, mapView),
      factoryIter(factoryStep > 0 ? factoryStep : 30) {}

template <typename GeneratorType, int MaxLevels>
void App::startAndPlay(GeneratorType gen, int mode, int startAbility) {
	Game<GeneratorType, MaxLevels> game(factoryIter, gen, mode);
	game.setMode(mode);
	std::vector<GameEventData> events;
	bool ok = game.startNewGame(startAbility, events);
	for (size_t i = 0; i < events.size(); i++) {
		output.showEvent(events[i]);
	}
	if (ok) {
		runGameLoop(game);
	}
}

template <typename GeneratorType, int MaxLevels>
void App::loadAndPlay(GeneratorType gen, int mode, const SavedGameState& loaded,
                      const std::string& savePath) {
	Game<GeneratorType, MaxLevels> game(factoryIter, gen, mode);
	game.setMode(mode);
	std::vector<GameEventData> events;
	if (game.loadFromSnapshot(loaded, savePath, events)) {
		for (size_t i = 0; i < events.size(); i++) {
			output.showEvent(events[i]);
		}
		runGameLoop(game);
	} else {
		for (size_t i = 0; i < events.size(); i++) {
			output.showEvent(events[i]);
		}
	}
}

template <typename GeneratorType, int MaxLevels>
void App::runGameLoop(Game<GeneratorType, MaxLevels>& game) {
	std::vector<GameEventData> events;

	while (!game.isGameOver() && !game.wantsMenu()) {
		if (game.getField() != nullptr) {
			output.renderMap(*game.getField());
			output.showMessage("Level: " + std::to_string(game.getLevel()) +
			                   " | Step: " + std::to_string(game.getStep()));
		}

		output.showControlsHint(input.getControls());
		Command cmd = input.readCommand();

		if (cmd == Command::ShowStats) {
			output.renderAllRobotsStats(game.getRobots());
			continue;
		}
		if (cmd == Command::ResistanceMap) {
			if (game.getField() != nullptr) {
				output.renderResistanceMap(*game.getField());
			}
			continue;
		}
		if (cmd == Command::SwitchMode) {
			output.cycleMapMode();
			continue;
		}
		if (cmd == Command::Save || cmd == Command::Load) {
			if (!game.canPlayerAct()) {
				output.showMessage("Cannot save/load while player cannot act.");
				continue;
			}
			output.showSavePathPrompt();
			std::string path = input.readSavePath();
			events.clear();

			SaveManager saveManager;
			if (cmd == Command::Save) {
				SavedGameState snap = game.makeSnapshot();
				std::string err;
				if (saveManager.saveToFile(path, snap, err)) {
					events.push_back(GameEventData{GameEvent::SaveSuccess, path});
				} else {
					events.push_back(GameEventData{GameEvent::SaveFailed, err});
				}
			} else {
				SavedGameState loaded;
				std::string err;
				if (!saveManager.loadFromFile(path, loaded, err)) {
					events.push_back(GameEventData{GameEvent::LoadFailed, err});
				} else {
					game.loadFromSnapshot(loaded, path, events);
				}
			}

			for (size_t i = 0; i < events.size(); i++) {
				output.showEvent(events[i]);
			}
			continue;
		}

		AbilityTarget targetParams;
		targetParams.field = game.getField();

		if (cmd == Command::UseRangedStrike) {
			Robot* user = nullptr;
			for (size_t i = 0; i < game.getRobots().size(); i++) {
				if (game.getRobots()[i] != nullptr &&
				    game.getRobots()[i]->getType() == RobotType::Player) {
					user = game.getRobots()[i];
					break;
				}
			}
			Robot* chosenTarget = nullptr;
			while (chosenTarget == nullptr) {
				output.showTargetPrompt();
				int tx = 0;
				int ty = 0;
				if (!input.readCoordinates(tx, ty)) {
					output.showMessage("Invalid input. Enter two integers.");
					continue;
				}
				chosenTarget = input.findTargetRobot(game.getRobots(), user, tx, ty);
				if (chosenTarget == nullptr) {
					output.showMessage("No robot at (" + std::to_string(tx) + ", " +
					                   std::to_string(ty) + "). Try again.");
				}
			}
			targetParams.targetRobot = chosenTarget;
		} else if (cmd == Command::UseTeleport) {
			bool coordsOk = false;
			while (!coordsOk) {
				output.showCoordinatesPrompt();
				if (input.readCoordinates(targetParams.x, targetParams.y)) {
					coordsOk = true;
				} else {
					output.showMessage("Invalid input. Enter two integers.");
				}
			}
		}

		events.clear();
		game.executeCommand(cmd, targetParams, events);
		for (size_t i = 0; i < events.size(); i++) {
			output.showEvent(events[i]);
		}

		while (game.canLevelUp() && !game.isGameOver()) {
			int abCount = game.getPlayerAbilityCount();
			int choice = 0;
			bool lvlChoiceOk = false;
			while (!lvlChoiceOk) {
				output.showLevelUpPrompt();
				if (input.readLevelUpChoice(choice)) {
					lvlChoiceOk = true;
				} else {
					output.showMessage("Invalid choice. Enter 1 or 2.");
				}
			}

			if (choice == 2 && abCount == 0 && abCount < 4) {
				choice = 1;
			}

			int subChoice = 0;
			if (choice == 1 && abCount < 4) {
				bool newAbOk = false;
				while (!newAbOk) {
					output.showNewAbilityPrompt();
					if (input.readNewAbilityChoice(subChoice)) {
						newAbOk = true;
					} else {
						output.showMessage("Invalid choice. Enter 1-4.");
					}
				}
			} else if (choice == 2 && abCount > 0) {
				bool upgOk = false;
				while (!upgOk) {
					output.showUpgradePrompt(abCount);
					if (input.readUpgradeChoice(abCount, subChoice)) {
						upgOk = true;
					} else {
						output.showMessage("Invalid choice. Enter 1-" + std::to_string(abCount) +
						                   ".");
					}
				}
			}

			events.clear();
			game.applyLevelUp(choice, subChoice, events);
			for (size_t i = 0; i < events.size(); i++) {
				output.showEvent(events[i]);
			}
		}
	}
}

void App::run() {
	bool running = true;
	while (running) {
		output.showMainMenu();
		int choice = input.readMenuChoice();

		if (choice == 3) {
			running = false;
			continue;
		}

		std::vector<GameEventData> events;
		if (input.didFallbackToDefaults()) {
			events.push_back(GameEventData{GameEvent::ControlsFallback, "using default controls"});
			for (size_t i = 0; i < events.size(); i++) {
				output.showEvent(events[i]);
			}
			events.clear();
		}

		if (choice == 2) {
			output.showSavePathPrompt();
			std::string savePath = input.readSavePath();

			SaveManager loader;
			SavedGameState loaded;
			std::string err;
			if (!loader.loadFromFile(savePath, loaded, err)) {
				events.push_back(GameEventData{GameEvent::LoadFailed, err});
				for (size_t i = 0; i < events.size(); i++) {
					output.showEvent(events[i]);
				}
				continue;
			}

			if (loaded.mode == 1) {
				loadAndPlay<FixedLevelGenerator, 1>(FixedLevelGenerator("level_1.txt"), 1, loaded,
				                                    savePath);
			} else if (loaded.mode == 3) {
				loadAndPlay<EndlessLevelGenerator, 0>(EndlessLevelGenerator(35), 3, loaded,
				                                      savePath);
			} else {
				loadAndPlay<RandomLevelGenerator, 5>(RandomLevelGenerator(5), 2, loaded, savePath);
			}
			continue;
		}

		output.showModePrompt();
		int mode = input.readModeChoice();

		int startAbility = 1;
		bool abilityOk = false;
		while (!abilityOk) {
			output.showStartAbilityPrompt();
			if (input.readAbilityChoice(startAbility)) {
				abilityOk = true;
			} else {
				output.showMessage("Invalid choice. Enter 1-4.");
			}
		}

		if (mode == 1) {
			output.showLevelPathPrompt();
			std::string path = input.readLevelPath();
			startAndPlay<FixedLevelGenerator, 1>(FixedLevelGenerator(path), mode, startAbility);
		} else if (mode == 2) {
			startAndPlay<RandomLevelGenerator, 5>(RandomLevelGenerator(5), mode, startAbility);
		} else {
			startAndPlay<EndlessLevelGenerator, 0>(EndlessLevelGenerator(35), mode, startAbility);
		}
	}
}