#pragma once
#include "basic.h"
#include "VarietyGenerator.h"

namespace Amaan {
	//Generates all unordered combinations of k elements from n elements
	class CombinationGenerator :public virtual VarietyGenerator
	{
	public:
		CombinationGenerator(uint32_t n, uint32_t k);
		virtual ~CombinationGenerator();

		void Next();

		uint64_t GetCount();

	private:
		uint32_t k;
	};
}
