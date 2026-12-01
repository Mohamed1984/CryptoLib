#include "CombinationGenerator.h"

namespace Amaan {

	CombinationGenerator::CombinationGenerator(uint32_t n, uint32_t k)
	{
		this->n = n;
		this->k = k;
		list.resize(k);
		for (uint32_t i = 0; i < k; i++)
			list[i] = i;
	}

	CombinationGenerator::~CombinationGenerator()
	{
	}


	void CombinationGenerator::Next()
	{
		int j = 0;
		do
		{
			list[k - 1 - j]++;
			if (list[k - 1 - j] < n - j)
			{
				for (int m = k - 1 - j + 1; m < k; m++)
				{
					list[m] = list[m - 1] + 1;
				}
				break;
			}
			else
			{
				j = j + 1;
				if (k - 1 - j == -1)
					break;
			}

		} while (true);
	}

	uint64_t CombinationGenerator::GetCount()
	{
		uint64_t count = 1;

		for (uint64_t i = n; i > (n - k); i--)
			count = count*i;

		count = count / factorial(k);

		return count;
	}
}