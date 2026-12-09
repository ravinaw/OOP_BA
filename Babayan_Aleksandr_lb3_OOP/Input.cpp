#include "Input.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif
#include "Robot.h"

Input::Input(std::istream& in, const std::string& controlsFile) : in(in) {
	loadControls(controlsFile);
}

bool Input::didFallbackToDefaults() const { return fallbackUsed; }

bool Input::readInt(int& value) {
	if (in >> value) {
		return true;
	}
	in.clear();
	in.ignore(10000, '\n');
	return false;
}

char Input::readKeyPress() {
#ifdef _WIN32
	if (&in == &std::cin) {
		int ch = _getch();
		if (ch == 0 || ch == 224) {
			if (_kbhit()) {
				(void)_getch();
			}
			return '\0';
		}
		return static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
	}
#else
	if (&in == &std::cin && isatty(STDIN_FILENO)) {
		termios oldt{};
		if (tcgetattr(STDIN_FILENO, &oldt) == 0) {
			termios newt = oldt;
			newt.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
			newt.c_cc[VMIN] = 1;
			newt.c_cc[VTIME] = 0;

			tcsetattr(STDIN_FILENO, TCSANOW, &newt);
			unsigned char ch = 0;
			ssize_t n = read(STDIN_FILENO, &ch, 1);
			tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

			if (n == 1) {
				return static_cast<char>(std::tolower(ch));
			}
			return '\0';
		}
	}
#endif
	std::string token;
	if (!(in >> token) || token.empty()) {
		return '\0';
	}
	return static_cast<char>(std::tolower(static_cast<unsigned char>(token[0])));
}

void Input::setDefaultControls() {
	controls.clear();
	controls['w'] = Command::MoveUp;
	controls['s'] = Command::MoveDown;
	controls['a'] = Command::MoveLeft;
	controls['d'] = Command::MoveRight;
	controls['i'] = Command::ShowStats;
	controls['x'] = Command::Skip;
	controls['r'] = Command::ResistanceMap;
	controls['q'] = Command::Quit;
	controls['h'] = Command::UseHeal;
	controls['t'] = Command::UseTeleport;
	controls['f'] = Command::UseRangedStrike;
	controls['e'] = Command::UseAreaStrike;
	controls['m'] = Command::SwitchMode;
	controls['v'] = Command::Save;
	controls['l'] = Command::Load;
	controls['b'] = Command::Menu;
}

bool Input::stringToCommand(const std::string& s, Command& out) const {
	if (s == "MoveUp") {
		out = Command::MoveUp;
		return true;
	}
	if (s == "MoveDown") {
		out = Command::MoveDown;
		return true;
	}
	if (s == "MoveLeft") {
		out = Command::MoveLeft;
		return true;
	}
	if (s == "MoveRight") {
		out = Command::MoveRight;
		return true;
	}
	if (s == "ShowStats") {
		out = Command::ShowStats;
		return true;
	}
	if (s == "Skip") {
		out = Command::Skip;
		return true;
	}
	if (s == "ResistanceMap") {
		out = Command::ResistanceMap;
		return true;
	}
	if (s == "Quit") {
		out = Command::Quit;
		return true;
	}
	if (s == "UseHeal") {
		out = Command::UseHeal;
		return true;
	}
	if (s == "UseTeleport") {
		out = Command::UseTeleport;
		return true;
	}
	if (s == "UseRangedStrike") {
		out = Command::UseRangedStrike;
		return true;
	}
	if (s == "UseAreaStrike") {
		out = Command::UseAreaStrike;
		return true;
	}
	if (s == "SwitchMode") {
		out = Command::SwitchMode;
		return true;
	}
	if (s == "Save") {
		out = Command::Save;
		return true;
	}
	if (s == "Load") {
		out = Command::Load;
		return true;
	}
	if (s == "Menu") {
		out = Command::Menu;
		return true;
	}
	return false;
}

void Input::loadControls(const std::string& path) {
	std::ifstream file(path);
	if (!file.is_open()) {
		fallbackUsed = true;
		setDefaultControls();
		return;
	}

	std::map<char, Command> parsed;
	std::set<Command> used;
	std::string line;

	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (line.empty()) continue;

		auto eq = line.find('=');
		if (eq == std::string::npos) {
			fallbackUsed = true;
			setDefaultControls();
			return;
		}

		std::string key = line.substr(0, eq);
		std::string cmdName = line.substr(eq + 1);
		Command cmd;
		if (key.size() != 1 || !stringToCommand(cmdName, cmd)) {
			fallbackUsed = true;
			setDefaultControls();
			return;
		}

		char keyChar = static_cast<char>(std::tolower(static_cast<unsigned char>(key[0])));
		if (parsed.count(keyChar) || used.count(cmd)) {
			fallbackUsed = true;
			setDefaultControls();
			return;
		}

		parsed[keyChar] = cmd;
		used.insert(cmd);
	}

	for (int i = 0; i <= static_cast<int>(Command::Menu); i++) {
		if (!used.count(static_cast<Command>(i))) {
			fallbackUsed = true;
			setDefaultControls();
			return;
		}
	}

	controls = parsed;
	fallbackUsed = false;
}

Command Input::readCommand() {
	char key = readKeyPress();
	if (key == '\0') {
		return Command::Invalid;
	}

	auto it = controls.find(key);
	if (it != controls.end()) {
		return it->second;
	}
	return Command::Invalid;
}

bool Input::readAbilityChoice(int& outChoice) {
	int choice = 0;
	if (readInt(choice) && choice >= 1 && choice <= 4) {
		outChoice = choice;
		return true;
	}
	return false;
}

bool Input::readLevelUpChoice(int& outChoice) {
	int choice = 0;
	if (readInt(choice) && (choice == 1 || choice == 2)) {
		outChoice = choice;
		return true;
	}
	return false;
}

bool Input::readNewAbilityChoice(int& outChoice) {
	int choice = 0;
	if (readInt(choice) && choice >= 1 && choice <= 4) {
		outChoice = choice;
		return true;
	}
	return false;
}

bool Input::readUpgradeChoice(int count, int& outIdx) {
	int idx = 0;
	if (readInt(idx) && idx >= 1 && idx <= count) {
		outIdx = idx;
		return true;
	}
	return false;
}

bool Input::readCoordinates(int& x, int& y) { return readInt(x) && readInt(y); }

Robot* Input::findTargetRobot(const std::vector<Robot*>& robots, Robot* user, int tx,
                              int ty) const {
	for (size_t i = 0; i < robots.size(); i++) {
		if (robots[i] == nullptr) continue;
		if (robots[i]->getX() == tx && robots[i]->getY() == ty && robots[i] != user) {
			return robots[i];
		}
	}
	return nullptr;
}

int Input::readMenuChoice() {
	int choice = 0;
	bool done = false;
	while (!done) {
		if (readInt(choice) && choice >= 1 && choice <= 3) {
			done = true;
		}
	}
	return choice;
}

std::string Input::readSavePath() {
	std::string path;
	if (in >> path) {
		return path;
	}
	in.clear();
	in.ignore(10000, '\n');
	return "";
}

const std::map<char, Command>& Input::getControls() const { return controls; }

int Input::readModeChoice() {
	int mode = 0;
	bool valid = false;
	while (!valid) {
		if (readInt(mode) && mode >= 1 && mode <= 3) {
			valid = true;
		}
	}
	return mode;
}

std::string Input::readLevelPath() {
	if (in.peek() == '\n') {
		in.get();
	}
	std::string path;
	if (std::getline(in, path)) {
		if (!path.empty() && path.back() == '\r') {
			path.pop_back();
		}
		return path.empty() ? "level_1.txt" : path;
	}
	in.clear();
	return "level_1.txt";
}