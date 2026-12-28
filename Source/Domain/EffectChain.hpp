#pragma once

#include "IEffect.hpp"

namespace Domain {
class EffectChain {
public:
	/**
	 * @brief 이펙트 하나를 고정 체인에 연결한다.
	 * @param effect 체인보다 오래 유지되는 외부 소유 이펙트
	 */
	explicit EffectChain(IEffect& effect) noexcept : effect_(effect) {}

	/**
	 * @brief 연결된 이펙트를 스테레오 블록당 한 번 호출한다.
	 * @param block 처리할 블록. 두 채널이 모두 비어 있으면 건너뛴다.
	 */
	void process(const AudioBlock& block) const noexcept;

private:
	IEffect& effect_;
};
}
