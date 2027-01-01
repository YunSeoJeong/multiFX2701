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
 * @param value 회전 시 부호 있는 상대 이동량, 누름 동작은 0, cw:양수, ccw:음수
 */
struct InputEvent {
	InputComponent component;
	GestureType gesture;
	std::int32_t value;
};
}
