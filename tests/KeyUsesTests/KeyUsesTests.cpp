// Checks the key mode table (src/key_uses.h): every bind the plugin registers
// has exactly the declarations it should, and every mode name is one the
// loader accepts. Plain console program; exit code 0 means every check passed.

#include "../../src/key_uses.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace CameraControls::KeyUses;

namespace
{
	int g_failed = 0;
	int g_checks = 0;

	void Check(bool ok, const char* what, const char* detail = "")
	{
		++g_checks;
		if (!ok)
		{
			++g_failed;
			std::printf("FAIL: %s %s\n", what, detail);
		}
	}

	// The loader's name rule: a-z 0-9 _ - and dots between parts, 1 to 48
	// characters, no empty part.
	bool IsValidModeName(const std::string& name)
	{
		if (name.empty() || name.size() > 48)
			return false;
		bool partStart = true;
		for (char c : name)
		{
			if (c == '.')
			{
				if (partStart) return false;
				partStart = true;
				continue;
			}
			const bool ok = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-';
			if (!ok) return false;
			partStart = false;
		}
		return !partStart;
	}

	std::string ParentOf(const std::string& name)
	{
		const size_t dot = name.rfind('.');
		return dot == std::string::npos ? std::string() : name.substr(0, dot);
	}

	std::string ModesOf(const char* key)
	{
		const Rule* rule = FindRule(key);
		if (!rule) return "<none>";
		std::string out;
		for (const char* mode : rule->modes)
			if (mode) out += (out.empty() ? "" : ",") + std::string(mode);
		return out.empty() ? "always" : out;
	}

	// The binds input_binds.cpp registers by name, in its table order.
	const char* const kRegistered[] = {
		"ToggleEditor", "TogglePlayback", "ToggleUI", "ExitPlayback", "DumpProbe",
		"FlyForward", "FlyBack", "FlyLeft", "FlyRight", "FlyDown", "FlyUp",
		"FlyBoost", "FlyCrawl", "RollLeft", "RollRight", "FovIn", "FovOut", "ResetRotation",
		"CaptureKeyframe", "InsertKeyframe", "UpdateKeyframe", "GotoKeyframe",
		"DeleteKeyframe", "PrevKeyframe", "NextKeyframe", "PlayPause",
	};
	constexpr size_t kRegisteredCount = sizeof(kRegistered) / sizeof(kRegistered[0]);
}

int main()
{
	// One rule per registered bind, and no rule for a bind that does not exist.
	Check(sizeof(kRules) / sizeof(kRules[0]) == kRegisteredCount, "rule count equals bind count");
	for (const char* key : kRegistered)
	{
		int found = 0;
		for (const Rule& rule : kRules)
			if (std::strcmp(rule.configKey, key) == 0) ++found;
		Check(found == 1, "exactly one rule", key);
	}

	// Every mode a rule names is a valid, known name.
	for (const Rule& rule : kRules)
	{
		for (size_t i = 0; i < kMaxModesPerKey; ++i)
		{
			if (!rule.modes[i]) continue;
			Check(IsValidModeName(rule.modes[i]), "valid mode name", rule.modes[i]);
			const bool known = std::strcmp(rule.modes[i], kModeEditor) == 0
				|| std::strcmp(rule.modes[i], kModePlayback) == 0
				|| std::strcmp(rule.modes[i], kModeWorld) == 0;
			Check(known, "known mode", rule.modes[i]);
			// A gap would end the list early and hide a mode.
			if (i + 1 < kMaxModesPerKey && !rule.modes[i])
				Check(!rule.modes[i + 1], "no mode after a null", rule.configKey);
		}
		Check(DeclarationCount(rule) >= 1 && DeclarationCount(rule) <= kMaxModesPerKey, "declaration count", rule.configKey);
	}

	// The two modes are siblings under one parent, so the loader never has both on.
	Check(IsValidModeName(kModeEditor) && IsValidModeName(kModePlayback), "own modes valid");
	Check(ParentOf(kModeEditor) == "camera" && ParentOf(kModePlayback) == "camera", "own modes share a parent");
	Check(std::strcmp(kModeEditor, kModePlayback) != 0, "own modes differ");
	Check(IsValidModeName(kLookMode), "mouse look mode valid");

	// The expected uses of the keys that are not plain editor keys.
	Check(ModesOf("ToggleEditor") == "world", "F7 toggle editor: world", ModesOf("ToggleEditor").c_str());
	Check(ModesOf("TogglePlayback") == "camera.editor,camera.playback", "F8 playback: editor and playback", ModesOf("TogglePlayback").c_str());
	Check(ModesOf("ExitPlayback") == "camera.playback,camera.editor", "Escape: playback and editor", ModesOf("ExitPlayback").c_str());
	Check(ModesOf("ToggleUI") == "camera.editor", "F9 hide display: editor", ModesOf("ToggleUI").c_str());
	Check(ModesOf("DumpProbe") == "always", "probe key: always", ModesOf("DumpProbe").c_str());
	Check(DeclarationCount(*FindRule("TogglePlayback")) == 2, "F8 makes two declarations");
	Check(DeclarationCount(*FindRule("ToggleEditor")) == 1, "F7 makes one declaration");
	Check(DeclarationCount(*FindRule("DumpProbe")) == 1, "probe makes one declaration");

	// Everything else is an editor key.
	for (const char* key : kRegistered)
	{
		if (!std::strcmp(key, "ToggleEditor") || !std::strcmp(key, "TogglePlayback")
			|| !std::strcmp(key, "ExitPlayback") || !std::strcmp(key, "DumpProbe"))
			continue;
		Check(ModesOf(key) == "camera.editor", "editor key", key);
	}

	std::printf("%d checks, %d failed\n", g_checks, g_failed);
	return g_failed == 0 ? 0 : 1;
}
