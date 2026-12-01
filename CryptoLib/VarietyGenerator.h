#pragma once
#include "basic.h"
#include <vector>

namespace Amaan {
	class VarietyGenerator
	{
	public:
		VarietyGenerator();
		virtual ~VarietyGenerator();

		void Reset();

		uint32_t operator[](int i);

		virtual void Next() = 0;

		uint64_t GetIndex();

		virtual uint64_t GetCount() = 0;
	protected:
		std::vector<uint32_t> list;
		uint32_t n;
		uint64_t varietyCounter;

		uint64_t factorial(uint64_t n);
	};
}
