#include "SHA3_512.h"
#include <cassert>

namespace Amaan {
	SHA3_512::SHA3_512() :SHA3(segmentBuffer)
	{
	}


	SHA3_512::~SHA3_512()
	{
		for (int i = 0; i < 576 / 8; i++)
			segmentBuffer[i] = 0;
	}

	int SHA3_512::C()
	{
		return 1024 / 8;
	}

	const int SHA3_512::d()
	{
		return 512 / 8;
	}
}