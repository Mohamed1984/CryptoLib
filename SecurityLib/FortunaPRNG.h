#pragma once
#include "RNG.h"
#include "AES_256.h"

namespace Amaan {
	class FortunaPRNG :
		public RNG
	{
	public:
		FortunaPRNG();
		virtual ~FortunaPRNG();

		// Inherited via RNG
		virtual void GenerateRandomBytes(uint8_t * data, int length) override;
		virtual uint64_t GenerateInt64() override;
		virtual uint32_t GenerateInt32() override;

		void Init();

		void AddRandomEvent(uint8_t sourceId, uint8_t poolId, uint8_t* data, int dataLen);

		void SetCurTime(uint64_t t);

	protected:
		const static int BlockSize = 16;
		const static int PoolSize = 128;
		const static int MinPoolSize = 64;
		uint8_t K[BlockSize * 2];
		uint8_t C[BlockSize];

		uint8_t pools[32][PoolSize];
		int poolLengths[32];
		uint32_t ReseedCounter;
	private:
		void generateBlocks(uint8_t out[], int blockCount);

		void incrementCounter();

		void reSeed(uint8_t* seed, int seedLen);

		AES_256 aes;

		//last get random data time in ms
		uint64_t lastTime, curTime;
	};
}
