#pragma once

#include "DSP/Sample.hpp"

#include <span>

namespace Domain {
/**
 * @brief 외부 버퍼를 참조하는 스테레오 블록. 두 채널의 샘플 구간은 서로 겹치지 않아야 한다.
 */
struct AudioBlock {
	std::span<DSP::Sample> left;
	std::span<DSP::Sample> right;
};
}
