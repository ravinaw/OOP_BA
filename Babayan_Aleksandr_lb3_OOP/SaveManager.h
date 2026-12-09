#pragma once

#include <string>

#include "SavedGameState.h"

class SaveManager {
   private:
	int statusCode(const std::string& name) const;
	int abilityCode(const std::string& name) const;
	Status* makeStatus(int code, int p1, int p2) const;
	Ability* makeAbility(int code, int level) const;
	bool fail(std::string& err, const char* msg) const;

   public:
	bool saveToFile(const std::string& filePath, const SavedGameState& state,
	                std::string& errorMessage) const;
	bool loadFromFile(const std::string& filePath, SavedGameState& outState,
	                  std::string& errorMessage) const;
};