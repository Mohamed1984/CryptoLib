#pragma once

#include "SHA3_512.h"
#include "RSAConverter.h"
#include "RNG.h"

#define BUFFER_LEN		(1024)

namespace Amaan {
	class VerifierBase
	{
	public:
		virtual bool Verify(InputStream& document, InputStream& signature) = 0;
		virtual ~VerifierBase();
	};

	template<int BitCount>
	class Verifier :
		public virtual RSAConverter<BitCount>, public virtual VerifierBase
	{
	public:
		Verifier()
		{
		}
		virtual ~Verifier()
		{
		}
		void SetParameters(PublicKey<BitCount> publicKey)
		{
			this->publicKey = publicKey;
		}

		bool Verify(InputStream& document, InputStream& signature)
		{
			uint8_t sign[BitCount / 8];
			signature.Read(sign, BitCount / 8);
			return Verify(document, sign);
		}

		//Processes a document and generates the digital signature
		bool Verify(InputStream& document, uint8_t* signature)
		{
			//hash length
			const static int DBLen = BitCount / 8 - DIGEST_LEN - 1;;
			const static int MDLen = SALT_LEN + PADDING_LEN + DIGEST_LEN;

			//calculate hash from message
			SHA3_512 sha3;
			//do hashing of input
			uint8_t messageBuffer[BUFFER_LEN];

			int readBytes;
			do {
				readBytes = document.Read(messageBuffer, BUFFER_LEN);
				sha3.WriteData(messageBuffer, readBytes);
			} while (readBytes > 0);
			sha3.EndData();

			uint8_t digest[DIGEST_LEN];
			sha3.GetHashResult(digest);

			//calculate raw signature from the supplied digital signature

			uint8_t rawSig[BitCount / 8];

			RSAConverter<BitCount>::rsa.Encrypt(signature, BitCount / 8, rawSig, RSAConverter<BitCount>::publicKey);

			//check bc field
			if (rawSig[BitCount / 8 - 1] != 0x01)
				return false;//INVALID_SIGNATURE_FORMAT;

			//generate DBMask
			uint8_t dbMask[DBLen];

			RSAConverter<BitCount>::MGF(rawSig + DBLen, DIGEST_LEN, dbMask, DBLen);

			//mask the DB
			for (int i = 0; i < DBLen; i++)
			{
				rawSig[i] ^= dbMask[i];
			}

			//check padding2 field
			for (int i = 0; i < PADDING_LEN; i++)
			{
				if (rawSig[i] != Padding2[i])
					return false;// INVALID_SIGNATURE_PADDING2;
			}

			//get salt !!
			uint8_t salt[SALT_LEN];
			for (int i = 0; i < SALT_LEN; i++)
				salt[i] = rawSig[DBLen - SALT_LEN + i];

			//construct MDash
			uint8_t MDash[MDLen];
			for (int i = 0; i < PADDING_LEN; i++)
				MDash[i] = Padding1[i];
			for (int i = 0; i < DIGEST_LEN; i++)
				MDash[PADDING_LEN + i] = digest[i];
			for (int i = 0; i < SALT_LEN; i++)
				MDash[PADDING_LEN + DIGEST_LEN + i] = salt[i];

			//hash MDash
			sha3.Reset();
			sha3.WriteData(MDash, MDLen);
			sha3.EndData();
			sha3.GetHashResult(digest);

			//compare digest with the digest of rawSig !

			for (int i = 0; i < DIGEST_LEN; i++)
			{
				if (rawSig[DBLen + i] != digest[i])
					return false;// INVALID_SIGNATURE_HASH;
			}

			return true;// ENCRYPTION_SUCESS;
		}


		void operator()(InputStream& in, OutputStream& out) override
		{
		}
	private:

		const static int DIGEST_LEN = 512 / 8;

		const static int SALT_LEN = 4;
		const static int PADDING_LEN = 4;

		const uint8_t Padding1[PADDING_LEN]{ 0x56,0x43,0x19,0xb2 };
		const uint8_t Padding2[PADDING_LEN]{ 0x18,0xf3,0xab,0xe3 };
	};
}