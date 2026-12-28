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

	// While one of these is on, the loader holds back every other mod's keys, so
	// the editor and a take can use any key. The mod's own keys follow their own
	// modes as before.
	inline constexpr const char* kFullTakeoverModes[] = { kModeEditor, kModePlayback };

	// The loader's own mode for "in a world".
	constexpr const char* kModeWorld = "world";

	constexpr size_t kMaxModesPerKey = 3;

	struct Rule
	{
		const char* configKey;
		const char* modes[kMaxModesPerKey];   // null-terminated; modes[0] null: always
		// Text for the use in the same slot of modes when it is not the
		// setting's own words (null: the setting's description).
		const char* modeText[kMaxModesPerKey];
	};

	// Escape also answers the pre-open notice. The notice only appears when
	// F7 is pressed, which needs a world, so that use is declared in "world".
	constexpr const char* kNoticeDismissText = "Dismiss the pre-open notice";

	inline constexpr Rule kRules[] = {
		// Mode keys
		{ "ToggleEditor",    { kModeWorld,    nullptr, nullptr } },   // entering needs a world
		{ "TogglePlayback",  { kModeEditor,   kModePlayback, nullptr } },
		{ "ToggleUI",        { kModeEditor,   nullptr, nullptr } },
		{ "ExitPlayback",    { kModePlayback, kModeEditor, kModeWorld }, { nullptr, nullptr, kNoticeDismissText } },
		{ "DumpProbe",       { nullptr,       nullptr, nullptr } },   // works in every state

		// Flying
		{ "FlyForward",      { kModeEditor, nullptr, nullptr } },
		{ "FlyBack",         { kModeEditor, nullptr, nullptr } },
		{ "FlyLeft",         { kModeEditor, nullptr, nullptr } },
		{ "FlyRight",        { kModeEditor, nullptr, nullptr } },
		{ "FlyDown",         { kModeEditor, nullptr, nullptr } },
		{ "FlyUp",           { kModeEditor, nullptr, nullptr } },
		{ "FlyBoost",        { kModeEditor, nullptr, nullptr } },
		{ "FlyCrawl",        { kModeEditor, nullptr, nullptr } },
		{ "RollLeft",        { kModeEditor, nullptr, nullptr } },
		{ "RollRight",       { kModeEditor, nullptr, nullptr } },
		{ "FovIn",           { kModeEditor, nullptr, nullptr } },
		{ "FovOut",          { kModeEditor, nullptr, nullptr } },
		{ "ResetRotation",   { kModeEditor, nullptr, nullptr } },

		// Editing
		{ "CaptureKeyframe", { kModeEditor, nullptr, nullptr } },
		{ "InsertKeyframe",  { kModeEditor, nullptr, nullptr } },
		{ "UpdateKeyframe",  { kModeEditor, nullptr, nullptr } },
		{ "GotoKeyframe",    { kModeEditor, nullptr, nullptr } },
		{ "DeleteKeyframe",  { kModeEditor, nullptr, nullptr } },
		{ "PrevKeyframe",    { kModeEditor, nullptr, nullptr } },
		{ "NextKeyframe",    { kModeEditor, nullptr, nullptr } },
		{ "PlayPause",       { kModeEditor, nullptr, nullptr } },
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

	// The key to declare for a bind. A config callback runs before the loader
	// has stored the new value, so for the bind that changed the callback's own
	// newValue wins; every other bind reads from the settings.
	inline const char* ComboFor(const char* configKey, const char* changedKey,
	                            const char* newValue, const char* fromSettings)
	{
		if (changedKey && newValue && *newValue && std::strcmp(configKey, changedKey) == 0)
			return newValue;
		return fromSettings;
	}

	// How many declarations a rule makes: one per mode, or one with no mode.
	inline size_t DeclarationCount(const Rule& rule)
	{
		size_t count = 0;
		while (count < kMaxModesPerKey && rule.modes[count])
			++count;
		return count ? count : 1u;
	}
}
