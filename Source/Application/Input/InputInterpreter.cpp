#include "InputInterpreter.hpp"

namespace Application::Input {
std::span<const InputEvent> InputInterpreter::process(const RawInputEvent& event) noexcept {
	update(event.timestampMs);
	const bool down = event.type == RawInputType::Pressed;
	if (event.component == RawInputComponent::EncoderRotation) {
		if (event.type == RawInputType::Rotate) {
			events_[count_++] = {InputComponent::PrimaryEncoder, GestureType::Rotate, event.value};
		}
	} else if (down || event.type == RawInputType::Released) {
		switch (event.component) {
		case RawInputComponent::EncoderPush:
			set_button(encoder_, down, event.timestampMs);
			break;
		case RawInputComponent::FootswitchA:
			set_footswitch(a_, b_, down, event.timestampMs);
			break;
		case RawInputComponent::FootswitchB:
			set_footswitch(b_, a_, down, event.timestampMs);
			break;
		default:
			break;
		}
	}
	return {events_.data(), count_};
}

std::span<const InputEvent> InputInterpreter::update(std::uint32_t nowMs) noexcept {
	count_ = 0;
	// 갱신이 늦어 여러 버튼이 동시에 기준을 넘겼다면 먼저 누른 순서로 보낸다.
	const std::array buttons{&encoder_, chord_ ? &*chord_ : &a_, chord_ ? nullptr : &b_};
	while (true) {
		Button* oldest = nullptr;
		for (auto* button : buttons) {
			if (!button || !button->down || button->longSent) {
				continue;
			}
			const auto heldMs = nowMs - button->pressedAtMs;
			if (heldMs >= settings_.longPressMs && (!oldest || heldMs > nowMs - oldest->pressedAtMs)) {
				oldest = button;
			}
		}
		if (!oldest) {
			break;
		}
		oldest->longSent = true;
		events_[count_++] = {oldest->component, GestureType::LongPress, 0};
	}
	return {events_.data(), count_};
}

void InputInterpreter::set_button(Button& button, bool down, std::uint32_t nowMs) noexcept {
	if (button.down == down) {
		return;
	}
	button.down = down;
	if (down) {
		button.pressedAtMs = nowMs;
		button.longSent = false;
	} else if (!button.longSent) {
		events_[count_++] = {button.component, GestureType::ShortPress, 0};
	}
}

void InputInterpreter::set_footswitch(Button& button, Button& other, bool down, std::uint32_t nowMs) noexcept {
	if (button.down == down) {
		return;
	}
	if (!chord_) {
		set_button(button, down, nowMs);
		if (down && other.down && !other.longSent && nowMs - other.pressedAtMs <= settings_.chordWindowMs) {
			chord_ = Button{InputComponent::FootswitchAB};
			set_button(*chord_, true, nowMs);
		}
		return;
	}

	// A+B가 끝나도 두 스위치를 모두 뗄 때까지 물리 상태만 추적한다.
	button.down = down;
	if (!down) {
		set_button(*chord_, false, nowMs);
		if (!other.down) {
			chord_.reset();
		}
	}
}
}
