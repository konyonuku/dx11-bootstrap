#pragma once
#include <Windows.h>

#include "GameTimer.h"

static int      frameCnt    =0;
static float    timeElapsed =0;

HWND CreateMainWindow(HINSTANCE, int, int);
void CalculateFrameStats(HWND hWnd, const GameTimer& gt);