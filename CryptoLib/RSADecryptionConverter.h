#pragma once
#include "RSAConverter.h"
#include "SHA3_512.h"
#include "SHA1_160.h"
#include "RNG.h"

namespace Amaan {
	template <int BitCount>
	class RSADecryptionConverter : public RSAConverter<BitCount>
	{
	public:
		RSADecryptionConverter()//RNG& r) : rand(r)
		{
		}
		virtual ~RSADecryptionConverter()
		{

		}

		void SetParameters(PublicKey<BitCount> publicKey, PrivateKey<BitCount> privateKey)
		{
			this->publicKey = publicKey;
			this->privateKey = privateKey;
		}



		virtual void operator()(InputStream& input, OutputStream& output) override
		{
			const static int hashSize = 160 / 8;

			const static int DBLen = (BitCount / 8) - hashSize - 1;

			const static int payLoadMaxCount = (BitCount / 8) - 2 * hashSize - 2;

			if (payLoadMaxCount <= 0)
			{
				//return ERROR_NO_SUITABLE_PAYLOAD_CONFIGURATION;
				throw RSADecryptionException(u8"حجم المفتاح المستخدم لفك التشفير صغير جدا");
			}

			uint8_t HL[hashSize];
			//supply empty string to the hash function
			SHA1_160 sha1;
			sha1.WriteData(nullptr, 0);
			sha1.EndData();
			sha1.GetHashResult(HL);

			do {
				uint8_t segment[BitCount / 8];

				//end of data
				if (input.EOS())
					break;
				//read Message bytes
				int bytesRead = input.Read(segment, BitCount / 8);

				//the input should be multiples of block size
				if (bytesRead < BitCount / 8)
				{
					//return ERROR_DECODE_INVALID_INPUT_DATA_SIZE;
					throw RSADecryptionException(u8"حجم البيانات المطلوب فك تشفيرها غير مناسب");
				}



				//decrypt segment
				RSAConverter<BitCount>::rsa.Decrypt(segment, BitCount / 8, segment, RSAConverter<BitCount>::publicKey,
					privateKey);

				//check validity of encrypted data
				if (segment[BitCount / 8 - 1] != 0x0)
					throw RSADecryptionException(u8"صيغة البيانات بعد فك التشفير غير سليمة");


				//calculate seedMask
				uint8_t seedMask[hashSize];

				RSAConverter<BitCount>::MGF(segment, DBLen, seedMask, hashSize);

				//apply seed mask to extract seed
				for (int i = 0; i < hashSize; i++)
				{
					segment[DBLen + i] ^= seedMask[i];
				}

				//now use seed to extract DB mask
				uint8_t dbMask[DBLen];

				RSAConverter<BitCount>::MGF(segment + DBLen, hashSize, dbMask, DBLen);

				//apply DB Mask
				for (int i = 0; i < DBLen; i++)
				{
					segment[i] = segment[i] ^ dbMask[i];
				}
				//find for 0x01 value which marks the end of data stream
				int endDataPointer = DBLen - hashSize - 1;
				while (endDataPointer >= 0 && segment[endDataPointer] == 0)
				{
					endDataPointer--;
				}
				if (endDataPointer == -1 || segment[endDataPointer] != 0x01)
					throw RSADecryptionException(u8"صيغة البيانات بعد فك التشفير غير سليمة");

				//if (segment[endDataPointer] != 0x01)
				//	throw RSADecryptionException(u8"���� ���� ��� �� ������� ��� �����2");


				int bytesWritten = output.Write(segment, endDataPointer);
				if (bytesWritten < endDataPointer)
				{
					//return OUTPUT_BUFFER_INSUFFICIENT;
					throw RSADecryptionException(u8"فشلت عملية نقل البيانات المفكوك تشفيرها إلى الوجهة");
				}
			} while (true);
		}


	private:
		//RNG& rand;

		PrivateKey<BitCount> privateKey;
	};
}
