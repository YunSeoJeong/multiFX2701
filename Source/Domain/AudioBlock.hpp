#pragma once

#include "DSP/Sample.hpp"

#include <span>

namespace Domain {
/**
 * @brief 외부 버퍼를 참조하는 스테레오 블록. 
 */
struct AudioBlock {
	std::span<DSP::Sample> left;
	std::span<DSP::Sample> right;
};
}
