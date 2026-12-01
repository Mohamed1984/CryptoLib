#include "VarietyGenerator.h"

namespace Amaan {

	VarietyGenerator::VarietyGenerator()
	{
		Reset();
	}


	VarietyGenerator::~VarietyGenerator()
	{
	}

	void VarietyGenerator::Reset()
	{
		varietyCounter = 0;
	}

	uint32_t VarietyGenerator::operator[](int i)
	{
		return list[i];
	}

	uint64_t VarietyGenerator::GetIndex()
	{
		return varietyCounter;
	}

	uint64_t VarietyGenerator::factorial(uint64_t n)
	{
		uint64_t f = 1;
		for (int i = 2; i <= n; i++)
			f = f*i;
		return f;
	}

}