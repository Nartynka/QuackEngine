#pragma once

namespace Quack
{
	inline struct Settings
	{
		bool bWarmStart = true;
		bool bPositionalCorrection = true;
		bool isWireframeMode = false;
		bool isPaused = false;
		bool shouldDoOneStep = false;
	} globalSettings;
}