#pragma once

class Robot;
class Field;

struct AbilityTarget {
	Robot* targetRobot = nullptr;
	int x = -1;
	int y = -1;
	Field* field = nullptr;
};