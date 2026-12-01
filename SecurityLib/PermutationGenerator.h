#pragma once
#include "basic.h"
#include "VarietyGenerator.h"

namespace Amaan {
	class PermutationGenerator :public virtual VarietyGenerator
	{
	public:
		PermutationGenerator(uint32_t n);
		virtual ~PermutationGenerator();

		void Next();

		uint64_t GetCount();


	};
}
