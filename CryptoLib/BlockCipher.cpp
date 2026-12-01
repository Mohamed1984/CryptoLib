#include "BlockCipher.h"
#include "basic.h"


namespace Amaan {
	BlockCipher::BlockCipher(AES& Aes) :aes(Aes)
	{
		for (int i = 0; i < BlockSize ; i++)
			iv[i] = 0;

		for (auto& e : Key)
			e = 0;
		keyLength = 0;

		counter = 0;
	}

	BlockCipher::~BlockCipher()
	{
		for (int i = 0; i < BlockSize; i++)
			iv[i] = 0;

		counter = 0;
		for (auto& e : Key)
			e = 0;
		keyLength = 0;
	}

	void BlockCipher::Begin()
	{
		counter = 0;
	}

	void BlockCipher::SetKey(uint8_t * key, int length)
	{
		if (length < 0 || length > (int)sizeof(Key))
			throw SizeException(u8"حجم المفتاح غير سليم");
		for (int i = 0; i < length; i++)
		{
			Key[i] = key[i];
		}
		keyLength = length;
	}


	void BlockCipher::Encipher(const uint8_t * input, uint8_t * output, int length)
	{
		int blockCount = length / BlockSize;
		int extraData = length%BlockSize;

		if (extraData != 0)
			throw FormatException(u8"حجم البيانات المطلوب تشفيرها غير سليم");

		int dataOffset = 0;
		for (int i = 0; i < blockCount; i++)
		{
			processBlock(input + dataOffset,
				output + dataOffset);
			dataOffset += BlockSize;
		}
	}

	int BlockCipher::EndEncipher(const uint8_t * input, uint8_t * output, int length)
	{
		int blockCount = length / BlockSize;
		int extraData = length%BlockSize;

		int outputCount = blockCount*BlockSize;

		int dataOffset = 0;
		for (int i = 0; i < blockCount; i++)
		{
			processBlock(input + dataOffset,
				output + dataOffset);
			dataOffset += BlockSize;
		}

		//pad the message
		uint8_t message[BlockSize];
		for (int i = 0; i < extraData; i++)
			message[i] = input[dataOffset + i];
		message[extraData] = 0x80;
		for (int i = extraData + 1; i < BlockSize; i++)
			message[i] = 0;

		processBlock(message, output + dataOffset);
		outputCount += BlockSize;

		return outputCount;

	}

	void BlockCipher::Decipher(uint8_t * input, uint8_t * output, int length)
	{
		int blockCount = length / BlockSize;
		int extraData = length%BlockSize;

		if (extraData != 0)
			throw FormatException(u8"حجم البيانات المطلوب فك تشفيرها غير سليم");


		int dataOffset = 0;
		for (int i = 0; i < blockCount; i++)
		{
			processBlock(input + dataOffset,
				output + dataOffset);
			dataOffset += BlockSize;
		}
	}

	int BlockCipher::EndDecipher(uint8_t * input, uint8_t * output, int length)
	{
		int blockCount = length / BlockSize;
		int extraData = length%BlockSize;

		if (extraData != 0)
			throw FormatException(u8"حجم البيانات المطلوب فك تشفيرها غير سليم");


		int dataOffset = 0;
		for (int i = 0; i < blockCount; i++)
		{
			processBlock(input + dataOffset,
				output + dataOffset);
			dataOffset += BlockSize;
		}

		//strip the 0x80 00 .. 00 padding, which lies in the last block
		if (length == 0)
			return -1;
		int retBytes = length - 1;
		while (retBytes >= length - BlockSize && output[retBytes] == 0)
		{
			retBytes--;
		}
		if (retBytes >= length - BlockSize && output[retBytes] == 0x80)
			return retBytes;
		else
			return -1;
	}

	void BlockCipher::GenerateIVRandomly(RNG & rng)
	{
		for (int i = 0; i < BlockSize; i++)
		{
			this->iv[i] = rng.GenerateInt32();
		}
	}

	void BlockCipher::processBlock(const uint8_t * input, uint8_t * output)
	{
		//form key
		uint8_t Kcurr[BlockSize];
		getCurrentKey(Kcurr);

		aes.Process(Kcurr);
		//encipher data
		for (int i = 0; i < BlockSize; i++)
			output[i] = input[i] ^ Kcurr[i];

		counter++;
	}

	void BlockCipher::getCurrentKey(uint8_t * Ki)
	{
		Ki[0] = iv[0];
		Ki[1] = iv[1];
		Ki[2] = iv[2];
		Ki[3] = iv[3];

		Ki[4] = iv[4];
		Ki[5] = iv[5];
		Ki[6] = iv[6];
		Ki[7] = iv[7];

		Ki[8] = counter & 0xff;
		Ki[9] = (counter >> 8) & 0xff;
		Ki[10] = (counter >> 16) & 0xff;
		Ki[11] = (counter >> 24) & 0xff;

		Ki[12] = (counter >> 32) & 0xff;
		Ki[13] = (counter >> 40) & 0xff;
		Ki[14] = (counter >> 48) & 0xff;
		Ki[15] = (counter >> 56) & 0xff;
	}

	void BlockCipher::SetIV(uint8_t * iv)
	{
		for (int i = 0; i < BlockSize; i++)
		{
			this->iv[i] = iv[i];
		}
	}

	void BlockCipher::GetIV(uint8_t * iv)
	{
		for (int i = 0; i < BlockSize; i++)
			iv[i] = this->iv[i];
	}

	void BlockCipher::GetEncipheredIV(uint8_t * iv)
	{
		uint8_t Kzero[BlockSize];
		for (auto& e : Kzero)
		{
			e = 0;
		}
		aes.Process(Kzero);

		for (int i = 0; i < BlockSize; i++)
			iv[i] = this->iv[i] ^ Kzero[i];
	}

	void BlockCipher::SetEncipheredIV(uint8_t * iv)
	{
		uint8_t Kzero[BlockSize];
		for (auto& e : Kzero)
		{
			e = 0;
		}
		aes.Process(Kzero);

		for (int i = 0; i < BlockSize; i++)
			this->iv[i] = iv[i] ^ Kzero[i];
	}
}