#include "Gain.hpp"

namespace DSP {
	Sample apply_gain(Sample sample, float gain) noexcept {
		return sample * gain;
	}
}
