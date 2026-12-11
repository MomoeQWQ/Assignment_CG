//return delta time, seconds since last frame
#pragma once
#include <chrono>

class Timer 
{
public:
	std::chrono::steady_clock::time_point last{};
	Timer() 
	{
		last = std::chrono::steady_clock::now();
	}

	float dt() 
	{
		auto now = std::chrono::steady_clock::now();
		float duration = std::chrono::duration<float>(now - last).count();
		last = now;
		return duration;
	}
};