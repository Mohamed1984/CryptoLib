#include "FortunaPRNG.h"

#include "SHA3_256.h"

#include "basic.h"

#include <cassert>


namespace Amaan {
	FortunaPRNG::FortunaPRNG()
	{
		lastTime = 0;
		curTime = 200;
		Init();
	}


	FortunaPRNG::~FortunaPRNG()
	{
		for (int i = 0; i < BlockSize; i++)
		{
			K[i] = 0;
			K[BlockSize + i] = 0;
			C[i] = 0;
		}
		for (int i = 0; i < 32; i++)
		{
			poolLengths[i] = 0;
			for (int k = 0; k < PoolSize; k++)
			{
				pools[i][k] = 0;
			}
		}
		
		ReseedCounter=0;
	}

	void FortunaPRNG::GenerateRandomBytes(uint8_t * data, int length)
	{
		if (poolLengths[0] >= MinPoolSize && (curTime - lastTime > 100))
		{
			lastTime = curTime;
			ReseedCounter++;
			uint8_t s[32 * 256 / 8];
			int sLen = 0;
			SHA3_256 hasher;
			for (int i = 0; i < 32; i++)
			{
				//Fortuna: pool i takes part in reseed number r only when 2^i divides r
				if (i > 0 && (ReseedCounter % (uint32_t(0x1) << i)) != 0)
					break;

				int& poolLen = poolLengths[i];
				uint8_t hash[256 / 8];

				hasher.Reset();
				hasher.WriteData(pools[i], poolLen);
				hasher.EndData();
				hasher.GetHashResult(hash);
				//add to s
				for (int j = 0; j < 256 / 8; j++)
					s[sLen + j] = hash[j];
				sLen += 256 / 8;
				poolLen = 0;
				for (auto& e : hash)
					e = 0;
			}
			reSeed(s, sLen);
			for (int i = 0; i < sLen; i++)
				s[i] = 0;
		}
		if (ReseedCounter <= 0)
			throw PRNGException(u8"لم يتم حقن المولد العشوائي");

		aes.SetKey(K);

		int blockNum = length / BlockSize;
		int extraBytes = length%BlockSize;
		generateBlocks(data, blockNum);
		if (extraBytes > 0)
		{
			uint8_t block[BlockSize];
			generateBlocks(block, 1);
			for (int i = 0; i < extraBytes; i++)
				data[blockNum*BlockSize + i] = block[i];
		}
		generateBlocks(K, 2);
	}

	uint64_t FortunaPRNG::GenerateInt64()
	{
		uint64_t ret;
		uint8_t* ptr = (uint8_t*)&ret;
		GenerateRandomBytes(ptr, 8);
		return ret;
	}

	uint32_t FortunaPRNG::GenerateInt32()
	{
		uint32_t ret;
		uint8_t* ptr = (uint8_t*)&ret;
		GenerateRandomBytes(ptr, 4);
		return ret;
	}

	void FortunaPRNG::Init()
	{
		ReseedCounter = 0;
		for (int i = 0; i < 16; i++)
		{
			C[i] = 0;
			K[i] = 0;
			K[i + 16] = 0;
			poolLengths[i] = 0;
			poolLengths[16 + i] = 0;
		}
	}

	void FortunaPRNG::reSeed(uint8_t* seed, int seedLen)
	{
		SHA3_256 sha;

		sha.WriteData(K, BlockSize * 2);

		sha.WriteData(seed, seedLen);

		sha.EndData();

		sha.GetHashResult(K);

		incrementCounter();
	}

	void FortunaPRNG::AddRandomEvent(uint8_t sourceId, uint8_t poolId, uint8_t* data, int dataLen)
	{
		assert(poolId >= 0 && poolId <= 31);
		assert(dataLen > 0 && dataLen <= 32);

		int& poolLength = poolLengths[poolId];

		if (dataLen + poolLengths[poolId] >= PoolSize)//squeeze data in pool
		{
			SHA3_256 sha3;
			sha3.WriteData(pools[poolId], poolLength);
			sha3.WriteData(data, dataLen);
			sha3.EndData();
			sha3.GetHashResult(pools[poolId]);
			poolLength = sha3.GetHashResultCount();
		}
		else
		{//simply add data
			for (int i = 0; i < dataLen; i++)
				pools[poolId][poolLength + i] = data[i];
			poolLengths[poolId] += dataLen;
		}
	}



	void FortunaPRNG::generateBlocks(uint8_t out[], int blockCount)
	{
		for (int m = 0; m < blockCount; m++)
		{
			for (int i = 0; i < BlockSize; i++)
			{
				out[m*BlockSize + i] = C[i];
			}
			aes.Process(&out[m*BlockSize]);
			incrementCounter();
		}
	}

	void FortunaPRNG::incrementCounter()
	{
		for (int i = 0; i < 16; i++)
		{
			C[i]++;
			if (C[i] != 0)
				break;
		}
	}
	void FortunaPRNG::SetCurTime(uint64_t t)
	{
		curTime = t;
	}
}