#pragma once

#include <string>

#include "Game.h"
#include "Input.h"
#include "LevelGenerator.h"
#include "Map.h"
#include "Output.h"

class App {
   private:
	Input input;
	Map mapView;
	Output output;
	int factoryIter;

	template <typename GeneratorType, int MaxLevels>
	void startAndPlay(GeneratorType gen, int mode, int startAbility);

	template <typename GeneratorType, int MaxLevels>
	void loadAndPlay(GeneratorType gen, int mode, const SavedGameState& loaded,
	                 const std::string& savePath);

	template <typename GeneratorType, int MaxLevels>
	void runGameLoop(Game<GeneratorType, MaxLevels>& game);

   public:
	explicit App(const std::string& controlsFile = "controls.txt", int factoryStep = 30);
	void run();
};