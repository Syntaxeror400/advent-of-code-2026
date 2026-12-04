#pragma once

#include <chrono>

class Chrono{
	const std::chrono::steady_clock::time_point start;

public:
	Chrono() : start (std::chrono::steady_clock::now()) {}

	float getTime(){
		auto end = std::chrono::steady_clock::now();
		std::chrono::duration<float> delta = end - start;
		return delta.count();
	}
};