#pragma once

#include <cstdint>

namespace Application::Input {
enum class RawInputComponent {
	EncoderRotation,
	EncoderPush,
	FootswitchA,
	FootswitchB
};

enum class RawInputType {
	Pressed,
	Released,
	Rotate
};

/**
 * @brief Adapter가 전달하는 물리 입력과 발생 시각.
 *
 * - `component`는 엔코더 회전부, 엔코더 버튼, 풋스위치 A 또는 B를 나타낸다.
 *
 * - `type`은 누름, 뗌, 회전을 구분한다.
 *
 * - `value`는 시계 방향 회전이면 양수, 반시계 방향 회전이면 음수, 누르거나 뗄 때는 0이다.
 *
 * - `timestampMs`는 입력이 발생한 시각을 밀리초 단위로 나타낸다.
 */
struct RawInputEvent {
	RawInputComponent component; ///< 입력이 발생한 물리 장치
	RawInputType type; ///< 원시 입력 종류
	std::int32_t value; ///< 부호 있는 회전량(누름과 뗌은 0)
	std::uint32_t timestampMs; ///< 입력 발생 시각(ms)
};
}
