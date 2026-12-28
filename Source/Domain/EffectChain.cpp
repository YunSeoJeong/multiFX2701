#include "EffectChain.hpp"

namespace Domain {
void EffectChain::process(const AudioBlock& block) const noexcept {
	if (!block.left.empty() || !block.right.empty()) {
		effect_.process(block);
	}
}
}
