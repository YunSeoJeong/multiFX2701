#pragma once

#include "AudioBlock.hpp"

namespace Domain {
class IEffect {
public:
	virtual ~IEffect() = default;

	/**
	 * @brief 스테레오 블록에 이펙트를 제자리에서 적용한다.
	 * @param block 각 채널의 실제 샘플 구간. 빈 채널은 건너뛴다.
	 */
	virtual void process(const AudioBlock& block) noexcept = 0;
};
}
