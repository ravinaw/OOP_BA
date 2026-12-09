#pragma once

#include <string>
#include <vector>

#include "Field.h"
#include "Robot.h"

struct SavedGameState {
	int level = 1;
	int step = 0;
	int factoryStep = 30;
	int mode = 2;
	Field field;
	std::vector<Robot*> robots;

	SavedGameState() : field(1, 1) {}
	~SavedGameState();
	SavedGameState(const SavedGameState& other);
	SavedGameState& operator=(const SavedGameState& other);

	bool isValid() const;
};