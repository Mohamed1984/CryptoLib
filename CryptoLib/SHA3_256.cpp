#include "SHA3_256.h"


namespace Amaan {
	SHA3_256::SHA3_256() :SHA3(segmentBuffer)
	{
	}

	SHA3_256::~SHA3_256()
	{
		for (int i = 0; i < (1600 - 512) / 8; i++)
			segmentBuffer[i] = 0;
	}

	int SHA3_256::C()
	{
		return 512 / 8;
	}

	const int SHA3_256::d()
	{
		return 256 / 8;
	}

}