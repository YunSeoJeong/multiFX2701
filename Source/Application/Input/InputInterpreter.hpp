#pragma once

#include "InputEvent.hpp"
#include "InputSettings.hpp"
#include "RawInputEvent.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace Application::Input {
/**
 * @brief 원시 입력과 시간 갱신을 발생 순서대로 받아 조작을 판정한다.
 * 반환된 이벤트는 다음 process 또는 update 호출 전까지 유효하다.
 */
class InputInterpreter {
public:
	/**
	 * @brief 입력 판정 기준을 복사해 저장한다.
	 * @param settings 길게 누름과 A+B 동시 입력의 시간 설정
	 */
	explicit InputInterpreter(InputSettings settings = {}) noexcept : settings_(settings) {}

	/**
	 * @brief 입력 시각까지의 길게 누름을 먼저 판정한 뒤 원시 입력을 처리한다.
	 * @param event 디바운스를 마친 원시 입력
	 * @return 이번 호출에서 확정된 이벤트 목록
	 */
	std::span<const InputEvent> process(const RawInputEvent& event) noexcept;

	/**
	 * @brief 새 입력이 없어도 누르고 있는 버튼의 길게 누름을 판정한다.
	 * @param nowMs 원시 입력과 같은 시계로 측정한 현재 시각(ms)
	 * @return 이번 호출에서 확정된 이벤트 목록
	 */
	std::span<const InputEvent> update(std::uint32_t nowMs) noexcept;

private:
	struct Button {
		InputComponent component;
		bool down = false;
		bool longSent = false;
		std::uint32_t pressedAtMs = 0;
	};

	void set_button(Button& button, bool down, std::uint32_t nowMs) noexcept;
	void set_footswitch(Button& button, Button& other, bool down, std::uint32_t nowMs) noexcept;

	InputSettings settings_;
	Button encoder_{InputComponent::PrimaryEncoder};
	Button a_{InputComponent::FootswitchA};
	Button b_{InputComponent::FootswitchB};
	std::optional<Button> chord_; // 첫 번째 뗌 이후에도 둘 다 뗄 때까지 유지한다.

	// 엔코더와 A, B의 길게 누름 3건에 회전 1건이 동시에 발생할 수 있다.
	std::array<InputEvent, 4> events_{};
	std::size_t count_ = 0;
};
}
