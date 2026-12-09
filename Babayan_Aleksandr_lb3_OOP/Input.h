#pragma once

#include <istream>
#include <map>
#include <string>
#include <vector>

#include "Types.h"

class Robot;

class Input {
   private:
	std::istream& in;
	std::map<char, Command> controls;
	bool fallbackUsed = false;

	bool readInt(int& value);
	char readKeyPress();
	void loadControls(const std::string& path);
	void setDefaultControls();
	bool stringToCommand(const std::string& s, Command& out) const;

   public:
	Input(std::istream& in, const std::string& controlsFile = "controls.txt");
	bool didFallbackToDefaults() const;
	Command readCommand();
	bool readAbilityChoice(int& outChoice);
	bool readLevelUpChoice(int& outChoice);
	bool readNewAbilityChoice(int& outChoice);
	bool readUpgradeChoice(int count, int& outIdx);
	bool readCoordinates(int& x, int& y);
	Robot* findTargetRobot(const std::vector<Robot*>& robots, Robot* user, int tx, int ty) const;
	int readMenuChoice();
	std::string readSavePath();
	const std::map<char, Command>& getControls() const;
	int readModeChoice();
	std::string readLevelPath();
};