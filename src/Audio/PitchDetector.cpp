#include "PitchDetector.h"
#include <cmath>
#include <algorithm>

float PitchDetector::estimatePitchHz(const float* x, int N, double fs)
{
	if (x == nullptr || N < 64 || fs <= 0.0) return -1.0f;

	int maxLag = std::min(N / 2, 2048);
	int minLag = std::max(1, (int)std::floor(fs / 1000.0));   // up to 1000 Hz
	int maxPitchLag = std::max(minLag+1, (int)std::floor(fs / 50.0)); // down to 50 Hz
	maxLag = std::min(maxLag, maxPitchLag);

	std::vector<double> ac(maxLag+1, 0.0);
	for (int lag = 0; lag <= maxLag; ++lag)
	{
		double sum = 0.0;
		for (int n = 0; n < N - lag; ++n)
			sum += (double)x[n] * (double)x[n + lag];
		ac[lag] = sum;
	}

	// find first significant peak after lag 0
	double prev = ac[0];
	int bestLag = -1;
	double bestVal = 0.0;
	for (int lag = minLag + 1; lag < maxLag - 1; ++lag)
	{
		if (ac[lag] > ac[lag-1] && ac[lag] > ac[lag+1])
		{
			if (ac[lag] > bestVal)
			{
				bestVal = ac[lag];
				bestLag = lag;
			}
		}
	}

	if (bestLag <= 0) return -1.0f;
	return (float)(fs / (double)bestLag);
}