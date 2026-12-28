#pragma once

#include "IEffect.hpp"

namespace Domain {
class Gain final : public IEffect {
public:
	/**
	 * @brief 다음 처리에 사용할 선형 게인을 설정한다.
	 * @param gain 유한한 선형 게인 계수 (0이면 무음, 1이면 원음)
	 */
	void set_gain(float gain) noexcept { gain_ = gain; }

	/**
	 * @brief 좌우 채널에 같은 게인을 적용한다.
	 * @param block 채널별로 실제 길이만큼 처리할 스테레오 블록
	 */
	void process(const AudioBlock& block) noexcept override;

private:
	float gain_ = 1.0f;
};
}
