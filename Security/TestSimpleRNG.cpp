#include "stdafx.h"
#include "TestSimpleRNG.h"

using namespace Amaan;


TestSimpleRNG::TestSimpleRNG()
{
}


TestSimpleRNG::~TestSimpleRNG()
{
}

bool TestSimpleRNG::Test()
{
	SimplePRNG rng;
	
	uint64_t x1 = rng.GenerateInt64();
	uint32_t x2 = rng.GenerateInt32();
	uint8_t data[0x100];

	rng.GenerateRandomBytes(data, 0x100);

	int cc = 0;

	return false;
}
