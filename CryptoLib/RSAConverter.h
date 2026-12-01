#pragma once

#include "RSA.h"
#include "StreamConverter.h"
#include "SHA1_160.h"

namespace Amaan {
	//Encoder and Decoder Error Codes
#define ENCRYPTION_SUCESS							0x0
#define ERROR_NO_SUITABLE_PAYLOAD_CONFIGURATION		0x1
#define ERROR_DECODE_INVALID_INPUT_DATA_SIZE		0x2
#define ERROR_DECODE_INVALID_BLOCK_FORMAT			0x3
#define OUTPUT_BUFFER_INSUFFICIENT					0x4
#define INVALID_SIGNATURE_FORMAT					0x5
#define INVALID_SIGNATURE_HASH						0x6
#define INVALID_SIGNATURE_PADDING1					0x7
#define INVALID_SIGNATURE_PADDING2					0x8


	template <int BitCount>
	class RSAConverter : public virtual StreamConverter
	{
	public:
		RSAConverter()
		{
			//Reset();
		}
		virtual ~RSAConverter()
		{

		}

		//virtual void Reset() = 0;
	protected:
		RSA<BitCount> rsa;

		PublicKey<BitCount> publicKey;

		void MGF(uint8_t* seed, int seedLen, uint8_t* maskData, int maskLen)
		{
			const static int hashBytes = 160 / 8;

			int loops = maskLen / hashBytes;
			if (maskLen % hashBytes > 0)
				loops++;

			SHA1_160 hasher;
			hasher.WriteData(seed, seedLen);
			hasher.EndData();

			uint8_t digest[hashBytes];
			hasher.GetHashResult(digest);

			int maskDataOffset = 0;
			for (int i = 0; i < loops; i++)
			{
				uint8_t C[4];
				C[0] = i & 0xff;
				C[1] = (i >> 8) & 0xff;
				C[2] = (i >> 16) & 0xff;
				C[3] = (i >> 24) & 0xff;

				for (int j = 0; j < hashBytes && maskDataOffset + j < maskLen; j++)
				{
					maskData[maskDataOffset + j] = digest[j];
				}

				for (int j = 0; j < 4 && maskDataOffset + hashBytes + j < maskLen; j++)
				{
					maskData[maskDataOffset + hashBytes + j] = C[j];
				}

				maskDataOffset += (hashBytes + 4);
			}
		}

	};
}
