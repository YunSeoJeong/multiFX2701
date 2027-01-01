#include "Application/Input/InputInterpreter.hpp"
#include "Application/Input/InputSettings.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <span>

namespace {
using namespace Application::Input;
using enum RawInputComponent;
using enum RawInputType;

void check_event(std::span<const InputEvent> events, InputComponent component,
	GestureType gesture, std::int32_t value = 0) {
	REQUIRE(events.size() == 1);
	CHECK(events[0].component == component);
	CHECK(events[0].gesture == gesture);
	CHECK(events[0].value == value);
}

TEST_CASE("엔코더 회전은 방향과 이동량을 즉시 전달한다", "[InputInterpreter]") {
	InputInterpreter input;

	for (int delta : {-7, 3}) {
		check_event(input.process({EncoderRotation, Rotate, delta, 10}),
			InputComponent::PrimaryEncoder, GestureType::Rotate, delta);
	}
}

TEST_CASE("엔코더를 499 ms에 떼면 짧게 한 번, 500 ms부터는 길게 한 번만 보낸다", "[InputInterpreter]") {
	InputInterpreter input;
	CHECK(input.process({EncoderPush, Pressed, 0, 100}).empty());
	CHECK(input.update(599).empty());

	SECTION("499 ms에 뗀다") {
		check_event(input.process({EncoderPush, Released, 0, 599}),
			InputComponent::PrimaryEncoder, GestureType::ShortPress);
	}
	SECTION("새 입력 없이 500 ms에 도달한다") {
		check_event(input.update(600), InputComponent::PrimaryEncoder, GestureType::LongPress);
	}
	SECTION("500 ms에 갱신과 동시에 뗀다") {
		check_event(input.process({EncoderPush, Released, 0, 600}),
			InputComponent::PrimaryEncoder, GestureType::LongPress);
	}

	CHECK(input.update(1200).empty());
	CHECK(input.process({EncoderPush, Released, 0, 1200}).empty());
}

TEST_CASE("50 ms 차이로 겹친 A+B는 두 번째 누름부터 500 ms를 센다", "[InputInterpreter]") {
	InputInterpreter input;
	CHECK(input.process({FootswitchB, Pressed, 0, 10}).empty());
	CHECK(input.process({FootswitchA, Pressed, 0, 60}).empty());
	CHECK(input.update(559).empty());

	SECTION("499 ms에 하나를 떼면 짧게 한 번만 보낸다") {
		check_event(input.process({FootswitchB, Released, 0, 559}),
			InputComponent::FootswitchAB, GestureType::ShortPress);
		CHECK(input.process({FootswitchB, Pressed, 0, 560}).empty());
	}
	SECTION("500 ms에 길게 한 번만 보낸다") {
		check_event(input.update(560), InputComponent::FootswitchAB, GestureType::LongPress);
	}

	CHECK(input.update(1100).empty());
	CHECK(input.process({FootswitchA, Released, 0, 1100}).empty());
	CHECK(input.process({FootswitchB, Released, 0, 1110}).empty());
	CHECK(input.process({FootswitchA, Pressed, 0, 1120}).empty());
	check_event(input.process({FootswitchA, Released, 0, 1130}),
		InputComponent::FootswitchA, GestureType::ShortPress);
}

TEST_CASE("51 ms 차이로 누르거나 겹치지 않은 A와 B는 개별 입력이다", "[InputInterpreter]") {
	InputInterpreter input;
	CHECK(input.process({FootswitchA, Pressed, 0, 0}).empty());

	SECTION("51 ms 차이로 겹친다") {
		CHECK(input.process({FootswitchB, Pressed, 0, 51}).empty());
		check_event(input.update(500), InputComponent::FootswitchA, GestureType::LongPress);
		CHECK(input.process({FootswitchA, Released, 0, 501}).empty());
	}
	SECTION("50 ms 이내에 눌러도 겹치지 않는다") {
		check_event(input.process({FootswitchA, Released, 0, 10}),
			InputComponent::FootswitchA, GestureType::ShortPress);
		CHECK(input.process({FootswitchB, Pressed, 0, 20}).empty());
	}
	check_event(input.process({FootswitchB, Released, 0, 510}),
		InputComponent::FootswitchB, GestureType::ShortPress);
}

TEST_CASE("생성자에 전달한 시간 설정으로 A+B와 길게 누름을 판정한다", "[InputInterpreter]") {
	InputInterpreter input{InputSettings{.longPressMs = 300, .chordWindowMs = 25}};
	CHECK(input.process({FootswitchA, Pressed, 0, 0}).empty());

	SECTION("25 ms 차이면 두 번째 누름부터 300 ms에 A+B를 보낸다") {
		CHECK(input.process({FootswitchB, Pressed, 0, 25}).empty());
		CHECK(input.update(324).empty());
		check_event(input.update(325), InputComponent::FootswitchAB, GestureType::LongPress);
	}
	SECTION("26 ms 차이면 각 스위치의 누름 시간을 따로 센다") {
		CHECK(input.process({FootswitchB, Pressed, 0, 26}).empty());
		check_event(input.update(300), InputComponent::FootswitchA, GestureType::LongPress);
		check_event(input.update(326), InputComponent::FootswitchB, GestureType::LongPress);
	}
}

TEST_CASE("시각이 최댓값에서 0으로 넘어가도 A+B와 길게 누름을 판정한다", "[InputInterpreter]") {
	InputInterpreter input;
	SECTION("두 누름 사이에 0으로 넘어간다") {
		CHECK(input.process({FootswitchA, Pressed, 0, UINT32_MAX - 49}).empty());
		CHECK(input.process({FootswitchB, Pressed, 0, 0}).empty());
		check_event(input.update(500), InputComponent::FootswitchAB, GestureType::LongPress);
	}
	SECTION("두 스위치를 누른 채 0으로 넘어간다") {
		CHECK(input.process({FootswitchA, Pressed, 0, UINT32_MAX - 59}).empty());
		CHECK(input.process({FootswitchB, Pressed, 0, UINT32_MAX - 9}).empty());
		CHECK(input.update(489).empty());
		check_event(input.update(490), InputComponent::FootswitchAB, GestureType::LongPress);
	}
}

TEST_CASE("중복 입력과 잘못된 입력 종류는 누름 판정을 바꾸지 않는다", "[InputInterpreter]") {
	InputInterpreter input;
	CHECK(input.process({FootswitchA, Released, 0, 0}).empty());
	CHECK(input.process({FootswitchA, Pressed, 0, 10}).empty());
	CHECK(input.process({FootswitchA, Pressed, 0, 100}).empty());
	CHECK(input.process({FootswitchA, Rotate, -1, 120}).empty());
	CHECK(input.process({EncoderRotation, Pressed, 0, 130}).empty());

	check_event(input.update(510), InputComponent::FootswitchA, GestureType::LongPress);
	CHECK(input.update(630).empty());
}

TEST_CASE("갱신이 늦어져도 길게 누름 세 건과 회전을 순서대로 전달한다", "[InputInterpreter]") {
	InputInterpreter input;
	input.process({FootswitchB, Pressed, 0, 0});
	input.process({EncoderPush, Pressed, 0, 10});
	input.process({FootswitchA, Pressed, 0, 60});

	const auto events = input.process({EncoderRotation, Rotate, -2, 600});

	REQUIRE(events.size() == 4);
	check_event(events.subspan(0, 1), InputComponent::FootswitchB, GestureType::LongPress);
	check_event(events.subspan(1, 1), InputComponent::PrimaryEncoder, GestureType::LongPress);
	check_event(events.subspan(2, 1), InputComponent::FootswitchA, GestureType::LongPress);
	check_event(events.subspan(3, 1), InputComponent::PrimaryEncoder, GestureType::Rotate, -2);
	CHECK(input.update(600).empty());
}
}
