#pragma once

#include <cstdint>

namespace Application::Input {
enum class InputComponent {
	PrimaryEncoder,
	FootswitchA,
	FootswitchB,
	FootswitchAB
};

enum class GestureType {
	Rotate,
	ShortPress,
	LongPress
};

/**
 * @brief InputInterpreter가 판정한 조작을 UI에 전달하는 이벤트.
 *
 * - `component`는 엔코더, 풋스위치 A, B 또는 A+B를 나타낸다.
 *
 * - `gesture`는 회전, 짧게 누름, 길게 누름을 구분한다.
 *
 * - `value`는 시계 방향 회전이면 양수, 반시계 방향 회전이면 음수, 누름 동작이면 0이다.
 */
struct InputEvent {
	InputComponent component; ///< A+B 동시 입력을 포함한 조작 대상
	GestureType gesture; ///< 판정된 조작 종류
	std::int32_t value; ///< 부호 있는 회전량(누름 동작은 0)
};
}
