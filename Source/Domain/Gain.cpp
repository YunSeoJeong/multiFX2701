#include "Gain.hpp"

#include "DSP/Gain.hpp"

#include <initializer_list>

namespace Domain {
void Gain::process(const AudioBlock& block) noexcept {
	for (auto channel : {block.left, block.right}) {
		for (auto& sample : channel) {
			sample = DSP::apply_gain(sample, gain_);
		}
	}
}
}
