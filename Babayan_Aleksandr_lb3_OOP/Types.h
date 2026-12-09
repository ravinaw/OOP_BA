#pragma once

#include <string>

enum class Command {
	MoveUp,
	MoveDown,
	MoveLeft,
	MoveRight,
	ShowStats,
	Skip,
	ResistanceMap,
	Quit,
	UseHeal,
	UseTeleport,
	UseRangedStrike,
	UseAreaStrike,
	SwitchMode,
	Save,
	Load,
	Menu,
	Invalid
};

enum class GameEvent {
	None,
	ControlsFallback,
	EmptyEnergy,
	MoveFailed,
	AbilityUsed,
	AbilityBlocked,
	EnemyKilled,
	LevelUp,
	Victory,
	Defeat,
	Slowed,
	InvalidCommand,
	SaveSuccess,
	SaveFailed,
	LoadSuccess,
	LoadFailed
};

struct GameEventData {
	GameEvent event = GameEvent::None;
	std::string detail;
};