#pragma once

// ---------------------------------------------------------------------------
// Key modes: which mode each key works in.
//
// The loader's Keys page shows a "When" column and only calls two keys a clash
// when their modes can be on at the same time. This table says, for every bind
// in input_binds.cpp, where its callback really acts. A bind with no entry
// works in any state. Pure data and no includes beyond the standard library,
// so the unit test can read it.
// ---------------------------------------------------------------------------

#include <cstddef>
#include <cstring>

namespace CameraControls::KeyUses
{
	// The mod's own modes (switched in the engine tick, see plugin.cpp).
	constexpr const char* kModeEditor     = "camera.editor";
	constexpr const char* kModePlayback   = "camera.playback";
	constexpr const char* kLabelEditor    = "Camera editor";
	constexpr const char* kLabelPlayback  = "Camera playback";

	// The loader's own mode for "in a world".
	constexpr const char* kModeWorld = "world";

	constexpr size_t kMaxModesPerKey = 2;

	struct Rule
	{
		const char* configKey;
		const char* modes[kMaxModesPerKey];   // null-terminated; modes[0] null: always
	};

	inline constexpr Rule kRules[] = {
		// Mode keys
		{ "ToggleEditor",    { kModeWorld,    nullptr } },   // entering needs a world
		{ "TogglePlayback",  { kModeEditor,   kModePlayback } },
		{ "ToggleUI",        { kModeEditor,   nullptr } },
		{ "ExitPlayback",    { kModePlayback, kModeEditor } },
		{ "DumpProbe",       { nullptr,       nullptr } },   // works in every state

		// Flying
		{ "FlyForward",      { kModeEditor, nullptr } },
		{ "FlyBack",         { kModeEditor, nullptr } },
		{ "FlyLeft",         { kModeEditor, nullptr } },
		{ "FlyRight",        { kModeEditor, nullptr } },
		{ "FlyDown",         { kModeEditor, nullptr } },
		{ "FlyUp",           { kModeEditor, nullptr } },
		{ "FlyBoost",        { kModeEditor, nullptr } },
		{ "FlyCrawl",        { kModeEditor, nullptr } },
		{ "RollLeft",        { kModeEditor, nullptr } },
		{ "RollRight",       { kModeEditor, nullptr } },
		{ "FovIn",           { kModeEditor, nullptr } },
		{ "FovOut",          { kModeEditor, nullptr } },
		{ "ResetRotation",   { kModeEditor, nullptr } },

		// Editing
		{ "CaptureKeyframe", { kModeEditor, nullptr } },
		{ "InsertKeyframe",  { kModeEditor, nullptr } },
		{ "UpdateKeyframe",  { kModeEditor, nullptr } },
		{ "GotoKeyframe",    { kModeEditor, nullptr } },
		{ "DeleteKeyframe",  { kModeEditor, nullptr } },
		{ "PrevKeyframe",    { kModeEditor, nullptr } },
		{ "NextKeyframe",    { kModeEditor, nullptr } },
		{ "PlayPause",       { kModeEditor, nullptr } },
	};

	// Mouse look is not a setting: the right button, fixed, editor only.
	constexpr const char* kLookCombo       = "RightMouseButton";
	constexpr const char* kLookDescription = "Hold to look around with the mouse";
	constexpr const char* kLookMode        = kModeEditor;

	// What the Home key does. It has no setting, so no description there.
	constexpr const char* kProbeDescription = "Write a control report to the log";

	inline const Rule* FindRule(const char* configKey)
	{
		for (const Rule& rule : kRules)
			if (std::strcmp(rule.configKey, configKey) == 0)
				return &rule;
		return nullptr;
	}

	// How many declarations a rule makes: one per mode, or one with no mode.
	inline size_t DeclarationCount(const Rule& rule)
	{
		return rule.modes[0] ? (rule.modes[1] ? 2u : 1u) : 1u;
	}
}
