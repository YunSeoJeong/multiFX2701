#include "Domain/AudioBlock.hpp"
#include "Domain/EffectChain.hpp"
#include "Domain/Gain.hpp"
#include "Domain/IEffect.hpp"
#include "DSP/Gain.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <span>

TEST_CASE("EffectChain에 Gain 하나를 연결하면 Gain 단독 처리와 출력이 같다", "[EffectChain]") {
	Domain::Gain gain;
	gain.set_gain(0.5f);
	const Domain::EffectChain chain{gain};
	const std::array<DSP::Sample, 3> input{-1, 0, 1};
	auto output = input;

	chain.process({output, {}});

	for (std::size_t i = 0; i < input.size(); ++i) {
		CHECK(output[i] == DSP::apply_gain(input[i], 0.5f));
	}
}

TEST_CASE("블록 길이가 달라도 지정한 구간에만 Gain이 적용된다", "[EffectChain]") {
	Domain::Gain gain;
	gain.set_gain(0.5f);
	const Domain::EffectChain chain{gain};
	for (std::size_t length : {0, 1, 17, 128}) {
		CAPTURE(length);
		std::array<DSP::Sample, 129> samples;
		samples.fill(1);
		auto expected = samples;
		std::fill_n(expected.begin(), length, 0.5f);

		chain.process({{}, std::span{samples}.first(length)});

		CHECK(samples == expected);
	}
}

TEST_CASE("왼쪽 채널에만 신호가 있으면 오른쪽 채널은 무음을 유지한다", "[EffectChain]") {
	Domain::Gain gain;
	gain.set_gain(0.5f);
	const Domain::EffectChain chain{gain};
	std::array<DSP::Sample, 3> left{-1, 0, 1};
	std::array<DSP::Sample, 3> right{};
	const std::array<DSP::Sample, 3> expectedLeft{-0.5f, 0, 0.5f};
	const auto silence = right;

	chain.process({left, right});

	CHECK(left == expectedLeft);
	CHECK(right == silence);
}

TEST_CASE("좌우 채널 길이가 다르면 각 채널의 실제 길이만큼 Gain을 적용한다", "[EffectChain]") {
	Domain::Gain gain;
	gain.set_gain(0.5f);
	const Domain::EffectChain chain{gain};
	std::array<DSP::Sample, 2> left{1, -1};
	std::array<DSP::Sample, 3> right{-0.5f, 0, 0.5f};
	const std::array<DSP::Sample, 2> expectedLeft{0.5f, -0.5f};
	const std::array<DSP::Sample, 3> expectedRight{-0.25f, 0, 0.25f};

	chain.process({left, right});

	CHECK(left == expectedLeft);
	CHECK(right == expectedRight);
}

TEST_CASE("연결된 Gain은 기본값으로 원음을 유지하고 다음 블록부터 변경값을 적용한다", "[EffectChain]") {
	Domain::Gain gain;
	const Domain::EffectChain chain{gain};
	std::array<DSP::Sample, 1> samples{0.75f};

	const Domain::AudioBlock block{samples, {}};
	chain.process(block);
	CHECK(samples[0] == 0.75f);

	gain.set_gain(0.5f);
	chain.process(block);
	CHECK(samples[0] == 0.375f);
}

TEST_CASE("체인은 빈 구간을 건너뛰고 다른 이펙트도 블록당 한 번 호출한다", "[EffectChain]") {
	struct CountingEffect final : Domain::IEffect {
		int calls = 0;
		void process(const Domain::AudioBlock&) noexcept override { ++calls; }
	};
	CountingEffect effect;
	const Domain::EffectChain chain{effect};
	std::array<DSP::Sample, 3> left{};
	std::array<DSP::Sample, 3> right{};

	chain.process({});
	CHECK(effect.calls == 0);

	chain.process({left, right});
	CHECK(effect.calls == 1);
}
