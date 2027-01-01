#pragma once

#include <cstdint>

namespace Application::Input {
/**
 * @brief 입력 판정 시간 설정(ms).
 *
 * - `longPressMs` 이상 누르고 있으면 길게 누름으로 판정한다.
 *
 * - `chordWindowMs` 이내에 첫 스위치를 누른 채 다른 스위치도 누르면 A+B로 판정한다.
 */
struct InputSettings {
	std::uint32_t longPressMs = 500; ///< 길게 누름으로 판정하는 최소 유지 시간(ms)
	std::uint32_t chordWindowMs = 50; ///< A+B로 판정하는 두 누름 사이의 최대 시간 차이(ms)
};
}
