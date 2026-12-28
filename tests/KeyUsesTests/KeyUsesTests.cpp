// Checks the key mode table (src/key_uses.h): every bind the plugin registers
// has exactly the declarations it should, and every mode name is one the
// loader accepts. Plain console program; exit code 0 means every check passed.

#include "../../src/bind_table.h"
#include "../../src/key_uses.h"
#include "../../src/plugin_config.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace CameraControls::KeyUses;
using CameraControls::Input::Binds::kBinds;
using CameraControls::Input::Binds::Action;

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

	constexpr size_t kBindCount = sizeof(kBinds) / sizeof(kBinds[0]);

	// The description the plugin declares for a bind: the setting's own words,
	// or the probe's fixed text. Null if the bind has neither.
	const char* DescriptionOf(const char* configKey)
	{
		for (const ConfigEntry& entry : CameraControlsConfig::CONFIG_ENTRIES)
			if (std::strcmp(entry.section, "Keybinds") == 0 && std::strcmp(entry.key, configKey) == 0)
				return entry.description;
		return nullptr;
	}
}

int main()
{
	// One rule per bind in the real table, and no rule for a bind that is not there.
	Check(sizeof(kRules) / sizeof(kRules[0]) == kBindCount, "rule count equals bind count");
	Check(kBindCount >= 1, "bind table is not empty");
	for (size_t i = 0; i < kBindCount; ++i)
	{
		const char* key = kBinds[i].configKey;
		int found = 0;
		for (const Rule& rule : kRules)
			if (std::strcmp(rule.configKey, key) == 0) ++found;
		Check(found == 1, "exactly one rule per bind", key);

		// Every bind makes at least one declaration with a description.
		const Rule* rule = FindRule(key);
		Check(rule && DeclarationCount(*rule) >= 1, "bind has a declaration", key);
		const char* description = kBinds[i].action == Action::DumpProbe ? kProbeDescription : DescriptionOf(key);
		Check(description && *description, "bind has a description", key);
	}
	for (const Rule& rule : kRules)
	{
		bool inTable = false;
		for (size_t i = 0; i < kBindCount; ++i)
			if (std::strcmp(kBinds[i].configKey, rule.configKey) == 0) inTable = true;
		Check(inTable, "rule belongs to a bind", rule.configKey);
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
	// Both modes are declared full takeover, and nothing else is.
	{
		bool editor = false, playback = false;
		size_t count = 0;
		for (const char* mode : kFullTakeoverModes)
		{
			++count;
			editor   = editor   || std::strcmp(mode, kModeEditor) == 0;
			playback = playback || std::strcmp(mode, kModePlayback) == 0;
		}
		Check(count == 2 && editor && playback, "editor and playback are the full takeover modes");
	}
	Check(IsValidModeName(kLookMode), "mouse look mode valid");
	Check(IsValidModeName(kModeWorld), "world mode valid");
	Check(kLookDescription && *kLookDescription && kProbeDescription && *kProbeDescription, "fixed descriptions set");

	// The expected uses of the keys that are not plain editor keys.
	Check(ModesOf("ToggleEditor") == "world", "F7 toggle editor: world", ModesOf("ToggleEditor").c_str());
	Check(ModesOf("TogglePlayback") == "camera.editor,camera.playback", "F8 playback: editor and playback", ModesOf("TogglePlayback").c_str());
	Check(ModesOf("ExitPlayback") == "camera.playback,camera.editor,world", "Escape: playback, editor and the notice in a world", ModesOf("ExitPlayback").c_str());
	Check(ModesOf("ToggleUI") == "camera.editor", "F9 hide display: editor", ModesOf("ToggleUI").c_str());
	Check(ModesOf("DumpProbe") == "always", "probe key: always", ModesOf("DumpProbe").c_str());
	Check(DeclarationCount(*FindRule("TogglePlayback")) == 2, "F8 makes two declarations");
	Check(DeclarationCount(*FindRule("ToggleEditor")) == 1, "F7 makes one declaration");
	Check(DeclarationCount(*FindRule("DumpProbe")) == 1, "probe makes one declaration");

	// Everything else is an editor key.
	for (size_t i = 0; i < kBindCount; ++i)
	{
		const char* key = kBinds[i].configKey;
		if (!std::strcmp(key, "ToggleEditor") || !std::strcmp(key, "TogglePlayback")
			|| !std::strcmp(key, "ExitPlayback") || !std::strcmp(key, "DumpProbe"))
			continue;
		Check(ModesOf(key) == "camera.editor", "editor key", key);
	}

	// A config callback fires before the value is stored: the changed bind takes
	// newValue, every other bind keeps what the settings say.
	Check(std::strcmp(ComboFor("FlyUp", "FlyUp", "Ctrl+E", "E"), "Ctrl+E") == 0, "changed bind uses newValue");
	Check(std::strcmp(ComboFor("FlyDown", "FlyUp", "Ctrl+E", "Q"), "Q") == 0, "other bind reads the settings");
	Check(std::strcmp(ComboFor("FlyUp", "FlyUp", "", "E"), "E") == 0, "empty newValue falls back to the settings");
	Check(std::strcmp(ComboFor("FlyUp", nullptr, nullptr, "E"), "E") == 0, "no change info reads the settings");

	std::printf("%d checks, %d failed\n", g_checks, g_failed);
	return g_failed == 0 ? 0 : 1;
}
