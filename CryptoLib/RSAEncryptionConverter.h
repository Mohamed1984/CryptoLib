#pragma once

#include "RSAConverter.h"
#include "SHA3_512.h"
#include "SHA1_160.h"
#include "RNG.h"

namespace Amaan {
	template <int BitCount>
	class RSAEncryptionConverter : public RSAConverter<BitCount>
	{
	public:
		RSAEncryptionConverter(RNG& r) :rand(r)
		{
		}
		virtual ~RSAEncryptionConverter()
		{

		}

		void SetParameters(PublicKey<BitCount> publicKey)
		{
			this->publicKey = publicKey;
		}

		virtual void operator()(InputStream& input, OutputStream& output) override
		{
			const static int hashSize = 160 / 8;

			const static int payLoadMaxCount = (BitCount / 8) - 2 * hashSize - 2;
			const static int DBLen = (BitCount / 8) - hashSize - 1;

			if (payLoadMaxCount <= 0)
			{
				//return ERROR_NO_SUITABLE_PAYLOAD_CONFIGURATION;
				throw RSAEncryptionException(u8"حجم المفتاح المستخدم للتشفير صغير جدا");
			}

			uint8_t HL[hashSize];
			//supply empty string to the hash function
			SHA1_160 sha1;
			sha1.WriteData(nullptr, 0);
			sha1.EndData();
			sha1.GetHashResult(HL);


			uint8_t seed[hashSize];
			do {
				uint8_t segment[BitCount / 8];

				//read Message bytes
				int bytesRead = input.Read(segment, payLoadMaxCount);

				if (bytesRead <= 0)
					break;

				int messageLength = bytesRead;
				segment[messageLength] = 0x01;
				for (int i = 0; i < payLoadMaxCount - messageLength; i++)
				{
					segment[messageLength + 1 + i] = 0;
				}
				for (int i = 0; i < hashSize; i++)
				{
					segment[payLoadMaxCount + 1 + i] = HL[i];
				}

				//generate seed and add it
				rand.GenerateRandomBytes(seed, hashSize);

				for (int i = 0; i < hashSize; i++)
				{
					segment[DBLen + i] = seed[i];
				}
				//add trailing zero
				segment[BitCount / 8 - 1] = 0;

				uint8_t dbMask[DBLen];

				RSAConverter<BitCount>::MGF(seed, hashSize, dbMask, DBLen);

				//adjust the DB part
				for (int i = 0; i < DBLen; i++)
				{
					segment[i] = segment[i] ^ dbMask[i];
				}

				uint8_t seedMask[hashSize];

				RSAConverter<BitCount>::MGF(segment, DBLen, seedMask, hashSize);

				for (int i = 0; i < hashSize; i++)
				{
					segment[DBLen + i] ^= seedMask[i];
				}

				//encrypt segment

				RSAConverter<BitCount>::rsa.Encrypt(segment, BitCount / 8, segment, RSAConverter<BitCount>::publicKey);
				int writtenBytes = output.Write(segment, BitCount / 8);

				if (writtenBytes < BitCount / 8)
					throw RSAEncryptionException(u8"حدث خطأ أثناء تسجيل البيانات المشفرة إلى الوجهة");

			} while (true);
		}

	private:
		RNG& rand;
	};
}