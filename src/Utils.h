#pragma once
template<typename T>
T clamp(T val, T min, T max) {
	if (val < min) {
		val = min;
	} else if (val > max) {
		val = max;
	}

	return val;
}