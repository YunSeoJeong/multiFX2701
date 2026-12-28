#include "DSP/Gain.hpp"
#include "DSP/Sample.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Gain이 1이면 원음이 유지된다", "[Gain]") {
	const DSP::Sample sample = 0.75f;

	const auto output = DSP::apply_gain(sample, 1.0f);

	REQUIRE(output == sample);
}

TEST_CASE("Gain이 0.5이면 부호가 유지되고 진폭이 절반이 된다", "[Gain]") {
	const DSP::Sample sample = -0.75f;

	const auto output = DSP::apply_gain(sample, 0.5f);

	REQUIRE(output == -0.375f);
}

TEST_CASE("Gain이 0이면 무음이 출력된다", "[Gain]") {
	const DSP::Sample sample = 0.75f;

	const auto output = DSP::apply_gain(sample, 0.0f);

	REQUIRE(output == 0.0f);
}
