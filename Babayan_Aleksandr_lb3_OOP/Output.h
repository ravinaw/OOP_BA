#pragma once

#include <map>
#include <ostream>
#include <string>
#include <vector>

#include "Field.h"
#include "Map.h"
#include "Robot.h"
#include "Types.h"

class Output {
   private:
	std::ostream& out;
	Map& mapView;
	const char* commandLabel(Command cmd) const;

   public:
	Output(std::ostream& out, Map& mapView);

	void showMessage(const std::string& msg);
	void showEvent(const GameEventData& data);

	void showStartAbilityPrompt();
	void showLevelUpPrompt();
	void showNewAbilityPrompt();
	void showUpgradePrompt(int count);
	void showCoordinatesPrompt();
	void showTargetPrompt();

	void renderMap(Field& field);
	void renderResistanceMap(Field& field);
	void renderAllRobotsStats(std::vector<Robot*>& robots);
	void cycleMapMode();
	void showMainMenu();
	void showSavePathPrompt();
	void showControlsHint(const std::map<char, Command>& controls);
	void showModePrompt();
	void showLevelPathPrompt();
};