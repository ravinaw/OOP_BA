#include "Output.h"

#include <map>

Output::Output(std::ostream& out, Map& mapView) : out(out), mapView(mapView) {}

void Output::showMessage(const std::string& msg) {
	if (!msg.empty()) {
		out << msg << '\n';
	}
}

void Output::showEvent(const GameEventData& data) {
	switch (data.event) {
		case GameEvent::None:
			break;
		case GameEvent::ControlsFallback:
			out << "Controls warning: " << data.detail << '\n';
			break;
		case GameEvent::EmptyEnergy:
			out << "Not enough energy.\n";
			break;
		case GameEvent::MoveFailed:
			out << "Move failed";
			if (!data.detail.empty()) {
				out << ": " << data.detail;
			}
			out << '\n';
			break;
		case GameEvent::AbilityUsed:
			out << "Used " << data.detail << ".\n";
			break;
		case GameEvent::AbilityBlocked:
			out << "Ability is blocked.\n";
			break;
		case GameEvent::EnemyKilled:
			out << "Enemy destroyed.\n";
			break;
		case GameEvent::LevelUp:
			out << "Level up!\n";
			break;
		case GameEvent::Victory:
			out << "VICTORY!\n";
			break;
		case GameEvent::Defeat:
			out << "DEFEAT!\n";
			break;
		case GameEvent::Slowed:
			out << "Robot is slowed and cannot move this turn.\n";
			break;
		case GameEvent::InvalidCommand:
			out << "Unknown command.\n";
			break;
		case GameEvent::SaveSuccess:
			out << "Game saved";
			if (!data.detail.empty()) {
				out << " to " << data.detail;
			}
			out << ".\n";
			break;
		case GameEvent::SaveFailed:
			out << "Failed to save game";
			if (!data.detail.empty()) {
				out << ": " << data.detail;
			}
			out << '\n';
			break;
		case GameEvent::LoadSuccess:
			out << "Game loaded";
			if (!data.detail.empty()) {
				out << " from " << data.detail;
			}
			out << ".\n";
			break;
		case GameEvent::LoadFailed:
			out << "Failed to load game";
			if (!data.detail.empty()) {
				out << ": " << data.detail;
			}
			out << '\n';
			break;
	}
}

void Output::showStartAbilityPrompt() {
	out << "\nChoose starting ability:\n"
	    << "1 - Heal\n"
	    << "2 - Teleport\n"
	    << "3 - Ranged Strike\n"
	    << "4 - Area Strike\n"
	    << "Choice: ";
}

void Output::showLevelUpPrompt() {
	out << "\nLevel up:\n"
	    << "1 - New ability\n"
	    << "2 - Upgrade existing ability\n"
	    << "Choice: ";
}

void Output::showNewAbilityPrompt() {
	out << "Choose new ability:\n"
	    << "1 - Heal\n"
	    << "2 - Teleport\n"
	    << "3 - Ranged Strike\n"
	    << "4 - Area Strike\n"
	    << "Choice: ";
}

void Output::showUpgradePrompt(int count) {
	out << "Choose ability to upgrade (1-" << count << "): ";
}

void Output::showCoordinatesPrompt() { out << "Enter X Y: "; }

void Output::showTargetPrompt() { out << "Enter target X Y: "; }


void Output::renderMap(Field& field) { mapView.printMap(out, field); }

void Output::renderResistanceMap(Field& field) { mapView.printResistanceMap(out, field); }

void Output::renderAllRobotsStats(std::vector<Robot*>& robots) {
	mapView.allRobotsStats(out, robots);
}

void Output::cycleMapMode() {
	mapView.cycleMode();
	out << "Display mode: " << mapView.getModeName() << '\n';
}

void Output::showMainMenu() {
	out << "\n=== MAIN MENU ===\n"
	    << "1 - New Game\n"
	    << "2 - Load Game\n"
	    << "3 - Exit\n"
	    << "Choice: ";
}

void Output::showSavePathPrompt() { out << "Save file name: "; }

const char* Output::commandLabel(Command cmd) const {
	switch (cmd) {
		case Command::MoveUp:
			return "Move up";
		case Command::MoveDown:
			return "Move down";
		case Command::MoveLeft:
			return "Move left";
		case Command::MoveRight:
			return "Move right";
		case Command::ShowStats:
			return "Show stats";
		case Command::Skip:
			return "Skip turn";
		case Command::ResistanceMap:
			return "Resistance map";
		case Command::Quit:
			return "Quit";
		case Command::UseHeal:
			return "Heal";
		case Command::UseTeleport:
			return "Teleport";
		case Command::UseRangedStrike:
			return "Ranged strike";
		case Command::UseAreaStrike:
			return "Area strike";
		case Command::SwitchMode:
			return "Switch map mode";
		case Command::Save:
			return "Save game";
		case Command::Load:
			return "Load game";
		case Command::Menu:
			return "Main menu";
		default:
			return "Unknown";
	}
}

void Output::showControlsHint(const std::map<char, Command>& controls) {
	out << "Controls: ";
	bool first = true;
	for (const auto& pair : controls) {
		if (!first) {
			out << " | ";
		}
		out << "[" << pair.first << "] " << commandLabel(pair.second);
		first = false;
	}
	out << '\n';
}

void Output::showModePrompt() {
	out << "\nChoose mode:\n"
	    << "1 - Fixed levels (from file)\n"
	    << "2 - Random levels (with difficulty growth)\n"
	    << "3 - Endless mode\n"
	    << "Choice: ";
}

void Output::showLevelPathPrompt() { out << "Enter path to level file (default 'level_1.txt'): "; }