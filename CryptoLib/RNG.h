#pragma once
#include "basic.h"

namespace Amaan {
	class RNG
	{
	public:
		RNG();
		virtual ~RNG();

		virtual void GenerateRandomBytes(uint8_t* data, int length) = 0;

		virtual uint64_t GenerateInt64() = 0;

		virtual uint32_t GenerateInt32() = 0;


		//virtual void Seed(uint64_t seed) = 0;


	};
}
