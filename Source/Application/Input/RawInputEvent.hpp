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
 * @param value 회전 시 부호 있는 상대 이동량, 누르거나 뗄 때는 0, cw:양수, ccw:음수
 * @param timestampMs 입력 발생 시각(ms)
 */
struct RawInputEvent {
	RawInputComponent component;
	RawInputType type;
	std::int32_t value; 
	std::uint32_t timestampMs;
};
}
