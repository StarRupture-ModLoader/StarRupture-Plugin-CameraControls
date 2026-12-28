#pragma once

// ---------------------------------------------------------------------------
// The bind table: every key the plugin registers by name, with its default.
// Pure data and no includes beyond the standard library, so the unit test reads
// the very table the plugin registers from.
// ---------------------------------------------------------------------------

namespace CameraControls::Input::Binds
{
	enum class Action
	{
		ToggleEditor, TogglePlayback, ToggleUI, ExitPlayback, DumpProbe,
		FlyForward, FlyBack, FlyLeft, FlyRight, FlyDown, FlyUp,
		FlyBoost, FlyCrawl,
		RollLeft, RollRight, FovIn, FovOut, ResetRotation,
		CaptureKeyframe, InsertKeyframe, UpdateKeyframe, GotoKeyframe,
		DeleteKeyframe, PrevKeyframe, NextKeyframe, PlayPause,
		Count
	};

	struct BindDef
	{
		Action      action;
		const char* configKey;
		const char* fallback;
		bool        wantsRelease;   // held keys need both edges
	};

	inline constexpr BindDef kBinds[] = {
		{ Action::ToggleEditor,    "ToggleEditor",    "F7",          false },
		{ Action::TogglePlayback,  "TogglePlayback",  "F8",          false },
		{ Action::ToggleUI,        "ToggleUI",        "F9",          false },
		{ Action::ExitPlayback,    "ExitPlayback",    "Escape",      false },

		// Diagnostic dump. Deliberately bound outside the editor's own keys
		// because the whole point is to sample the world when the plugin is
		// idle and the character will not respond -- at which point every
		// editor key is inert by design.
		//
		// Home rather than the obvious F10: F10 is a Windows *system* key, so
		// pressing it sends WM_SYSKEYDOWN and, unhandled, activates the window
		// menu -- which steals focus and stops input reaching the game. For a
		// key whose entire job is diagnosing input that has stopped reaching
		// the game, that is the one thing it must not do.
		{ Action::DumpProbe,       "DumpProbe",       "Home",        false },

		{ Action::FlyForward,      "FlyForward",      "W",           true  },
		{ Action::FlyBack,         "FlyBack",         "S",           true  },
		{ Action::FlyLeft,         "FlyLeft",         "A",           true  },
		{ Action::FlyRight,        "FlyRight",        "D",           true  },
		{ Action::FlyDown,         "FlyDown",         "Q",           true  },
		{ Action::FlyUp,           "FlyUp",           "E",           true  },
		{ Action::FlyBoost,        "FlyBoost",        "LeftShift",   true  },
		{ Action::FlyCrawl,        "FlyCrawl",        "LeftControl", true  },
		{ Action::RollLeft,        "RollLeft",        "Z",           true  },
		{ Action::RollRight,       "RollRight",       "C",           true  },
		{ Action::FovIn,           "FovIn",           "R",           true  },
		{ Action::FovOut,          "FovOut",          "F",           true  },
		{ Action::ResetRotation,   "ResetRotation",   "X",           false },

		{ Action::CaptureKeyframe, "CaptureKeyframe", "K",           false },

		// "I", not the more obvious "Shift+K". Shift and Ctrl are the boost and
		// crawl modifiers, so *any* Shift+ or Ctrl+ default collides with
		// ordinary flying: the hand holding Shift to cover ground is the one
		// reaching for K, and every keyframe taken at speed came out as an
		// insert rather than an append (and, with nothing selected, an insert at
		// the *front* of the timeline). Modifier shadowing below stops that
		// being two keyframes; only a plain key stops it being the wrong one.
		//
		// Existing installs keep whatever their ini already says -- the schema
		// only supplies a default for a key that is absent.
		{ Action::InsertKeyframe,  "InsertKeyframe",  "I",           false },
		{ Action::UpdateKeyframe,  "UpdateKeyframe",  "U",           false },
		{ Action::GotoKeyframe,    "GotoKeyframe",    "G",           false },
		{ Action::DeleteKeyframe,  "DeleteKeyframe",  "Delete",      false },
		{ Action::PrevKeyframe,    "PrevKeyframe",    "Comma",       false },
		{ Action::NextKeyframe,    "NextKeyframe",    "Period",      false },
		{ Action::PlayPause,       "PlayPause",       "SpaceBar",    false },
	};
}
