#pragma once

#ifdef _DEBUG
	#include "Log.h"
	// Assert has to have expression that is true to keep the program working
	#define QUACK_ASSERT(expresion, ...) { if(!(expresion)) { QUACK_ERROR(__VA_ARGS__); __debugbreak(); } }
#else
	#define QUACK_ASSERT(expresion, ...)
#endif
