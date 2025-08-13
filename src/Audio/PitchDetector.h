#pragma once

#include <vector>

class PitchDetector
{
public:
	float estimatePitchHz(const float* samples, int numSamples, double sampleRate);
};