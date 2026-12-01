#include "PermutationGenerator.h"

namespace Amaan {
	PermutationGenerator::PermutationGenerator(uint32_t n)
	{
		this->n = n;
		list.resize(n);
		for (uint32_t i = 0; i < n; i++)
			list[i] = i;
	}

	PermutationGenerator::~PermutationGenerator()
	{
	}


	void PermutationGenerator::Next()
	{
		int i;
		for (i = 1; i < n; i++)
		{
			if (list[i] > list[i - 1])
				break;
		}
		if (i == n)//end of permutations
		{
			Reset();
			return;
		}
		//reverse elements from 0-->i-1
		auto middle = (i - 1) / 2;
		for (int j = 0; j <= middle; j++)
		{
			auto temp = list[j];
			list[j] = list[(i - 1) - j];
			list[(i - 1) - j] = temp;
		}
		//choose element in 0-->i-1 that is just smaller than element at i

		auto min = list[i];
		int j;
		for (j = 0; j <= i; j++)
		{
			if (list[j] >= list[i])
			{
				//element at j-1 is the desired element
				auto temp = list[i];
				list[i] = list[j - 1];
				list[j - 1] = temp;
				break;
			}
		}
		varietyCounter++;
	}


	uint64_t PermutationGenerator::GetCount()
	{
		uint64_t count = 1;
		for (uint64_t i = 2; i <= n; i++)
			count = count*i;
		return count;
	}
}