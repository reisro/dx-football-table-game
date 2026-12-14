#pragma once

#ifndef DX_TIMER_H
#define DX_TIMER_H

#include "pch.h"
#include <Windows.h>
#include <chrono> 
#include <timeapi.h>
#include <profileapi.h>
#include <string>

using clock_c = std::chrono::high_resolution_clock;
using seconds = std::chrono::duration<yeDouble>;

class DX_API YETimer
{
public:
					YETimer();
					YETimer(const YETimer& rhs);
	virtual        ~YETimer();

	//-------------------------------------------------------------------------
	// Public Static Functions
	//-------------------------------------------------------------------------
	static void     CreateInstance();
	static YETimer* GetInstance();

	//-------------------------------------------------------------------------
	// Public Methods
	//-------------------------------------------------------------------------
	void			Tick();
	yeInt64			GetTicks();
	yeInt64			GetElapsedTime();
	std::chrono::steady_clock::duration GetCurrTime();
	bool			Countdown(int duration);
	void			ResetCountdown();
	void			NowTime();
	yeDouble		GetDeltaTime();
	yeInt64			GetPerformanceCounter();
	void			UpdateLastTime();

	inline yeInt64	GetPerformanceFrequency() const { return performanceFrequency; }
	std::chrono::steady_clock::time_point GetStartTime() const { return startTime; }
protected:
	static YETimer* Singleton;

private:

	std::chrono::steady_clock::time_point		startTime;
	std::chrono::steady_clock::time_point		lastTime;

	seconds			currentTime;
	yeInt64			performanceFrequency;
	yeDouble		deltaTime;
	yeDouble		elapsedTime;
	yeDouble		secondsPerTick;
};

#endif DX_TIMER_H