

#include "SimplePRNG.h"

namespace Amaan {

	SimplePRNG::SimplePRNG()
	{

		Seed(1);
	}


	SimplePRNG::~SimplePRNG()
	{
		u = 0; v = 0; w = 0;
	}

	void SimplePRNG::GenerateRandomBytes(uint8_t * data, int length)
	{
		uint64_t* ptr64 = (uint64_t*)data;
		for (int i = 0; i < length / sizeof(uint64_t); i++)
		{
			*ptr64 = GenerateInt64();
			ptr64++;
		}
		uint8_t* ptr8 = (uint8_t*)ptr64;
		while (ptr8 < data + length)
		{
			*ptr8 = GenerateInt64();
			ptr8++;
		}
	}

	uint64_t SimplePRNG::GenerateInt64()
	{
		u = u * 2862933555777941757LL + 7046029254386353087LL;
		v ^= v >> 17;
		v ^= v << 31;
		v ^= v >> 8;
		w = 4294957665U * (w & 0xffffffff) + (w >> 32);
		uint64_t x = u ^ (u << 21);
		x ^= x >> 35;
		x ^= x << 4;
		return (x + v) ^ w;
	}

	uint32_t SimplePRNG::GenerateInt32()
	{
		return GenerateInt64();
	}

	void SimplePRNG::Seed(uint64_t seed)
	{
		w = 1;
		v = 4101842887655102017LL;
		u = seed^v;
		GenerateInt64();
		v = u;
		GenerateInt64();
		w = v;
		GenerateInt64();
	}
}