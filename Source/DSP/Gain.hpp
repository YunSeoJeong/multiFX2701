#pragma once

#include "Sample.hpp"

namespace DSP {
	/**
	 * @brief 오디오 샘플 하나에 선형 게인을 적용한다.
	 * @param sample 유한한 입력 오디오 샘플
	 * @param gain 선형 게인 계수 (0이면 무음, 1이면 원음)
	 * @return 입력 샘플에 게인 계수를 곱한 값
	 */
	Sample apply_gain(Sample sample, float gain) noexcept;
}
