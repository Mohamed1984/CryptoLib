#pragma once
#include "RNG.h"

namespace Amaan {
	class SimplePRNG :
		public RNG
	{
	public:
		SimplePRNG();
		virtual ~SimplePRNG();

		// Inherited via RNG
		virtual void GenerateRandomBytes(uint8_t * data, int length) override;
		virtual uint64_t GenerateInt64() override;
		virtual uint32_t GenerateInt32() override;

		void Seed(uint64_t seed);

		uint64_t u, v, w;
	};
}
