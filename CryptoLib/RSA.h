#pragma once
#include "KeyPairGenerator.h"
#include "IntTools.h"

namespace Amaan {
	enum ErrorCode
	{
		SUCCESS = 0,
		NOT_ALIGNED_BUFFER = 1,
		//INSUFFICIENT_OUT_BUFFER=2
	};
	template<int BitCount>
	class RSA
	{
	public:
		typedef LongInteger<BitCount> LInt;
		typedef ModInteger<BitCount> MInt;
		RSA()
		{
			is_initialized = false;
			eCalculated = false;
		}
		virtual ~RSA() {}


		//Encrypt function
		//dataLen should be multiple of block length
		//overflowMask is used to signify occurence of overflow in each block
		//no. of overflowMask words = no. of blocks /sizeof(uint64_t)
		//each bit represents one block, it is inverted when overflow happens
		ErrorCode Encrypt(uint8_t* dataIn, int dataLen, uint8_t* dataOut,
			PublicKey<BitCount> publicKey, uint64_t overflowMask[] = nullptr)
		{
			if (is_initialized == false || montData.n != publicKey.n)
			{
				IntTools<BitCount>::InitMontgomeryMul(publicKey.n, montData);
				is_initialized = true;
			}
			int blockBytes = BitCount / (sizeof(uint8_t) * 8);

			if (dataLen%blockBytes != 0)
			{
				return NOT_ALIGNED_BUFFER;
			}
			int blockCount = dataLen / blockBytes;
			uint8_t* srcPtr = dataIn;
			uint8_t* dstPtr = dataOut;

			for (int i = 0; i < blockCount; i++)
			{
				LInt x;

				x.FromByteArray(srcPtr);
				if (x >= montData.n)
				{
					x = x - montData.n;
					//we generate the keys such that n is full precision
					assert(x < montData.n);
					if (overflowMask != nullptr)//overflow happened
					{
						int wordIndex = i / sizeof(uint64_t);
						int bitIndex = i % sizeof(uint64_t);
						overflowMask[wordIndex] ^= (((uint64_t)0x1) << bitIndex);
					}
				}


				LInt y;

				y = IntTools<BitCount>::MontPower(x, publicKey.d, montData);

				//y=x.Power(publicKey.d);

				y.ToByteArray(dstPtr);

				srcPtr += blockBytes;
				dstPtr += blockBytes;
			}
			return SUCCESS;
		}

		ErrorCode Decrypt(uint8_t* dataIn, int dataLen, uint8_t* dataOut,
			PublicKey<BitCount> publicKey, PrivateKey<BitCount> privateKey, uint64_t overflowMask[] = nullptr)
		{
			if (is_initialized == false || montData.n != publicKey.n || eCalculated == false)
			{
				LInt p_1 = privateKey.p - 1;
				LInt q_1 = privateKey.q - 1;

				LInt phi_n = p_1*q_1;

				LInt d = publicKey.d;

				MInt dmod = MInt(phi_n, d);

				MInt emod = IntTools<BitCount>::GetInverse(dmod);

				e = (LInt)emod;

				eCalculated = true;
			}

			if (is_initialized == false || montData.n != publicKey.n)
			{
				IntTools<BitCount>::InitMontgomeryMul(publicKey.n, montData);
				is_initialized = true;
			}

			int blockBytes = BitCount / (sizeof(uint8_t) * 8);

			if (dataLen%blockBytes != 0)
			{
				return NOT_ALIGNED_BUFFER;
			}


			int blockCount = dataLen / blockBytes;
			uint8_t* srcPtr = dataIn;
			uint8_t* dstPtr = dataOut;

			for (int i = 0; i < blockCount; i++)
			{
				LInt x;

				x.FromByteArray(srcPtr);

				LInt y;

				y = IntTools<BitCount>::MontPower(x, e, montData);

				if (overflowMask != nullptr)//overflow during encryption
				{
					int wordIndex = i / sizeof(uint64_t);
					int bitIndex = i % sizeof(uint64_t);
					if (overflowMask[wordIndex] & (((uint64_t)0x1) << bitIndex))
						y = y + montData.n;
				}

				y.ToByteArray(dstPtr);

				srcPtr += blockBytes;
				dstPtr += blockBytes;
			}
			return SUCCESS;
		}

	private:
		MontData<BitCount> montData;
		bool is_initialized;
		bool eCalculated;
		LInt e;
	};
}
