#pragma once
#include "AES.h"
#include "RNG.h"
//Encipher data using CTR mode

namespace Amaan {
	class BlockCipher
	{
	public:
		BlockCipher(AES& aes);
		virtual ~BlockCipher();

		void Begin();
		void SetKey(uint8_t* key, int length);
		void SetIV(uint8_t* iv);
		void GetIV(uint8_t* iv);

		//get iv encrypted
		void GetEncipheredIV(uint8_t* iv);
		//sets iv from its encrypted 
		void SetEncipheredIV(uint8_t* iv);

		//encipher data
		//output and input buffer should be multiple block sizes
		void Encipher(const uint8_t* input, uint8_t* output, int length);

		//encipher end of stream data
		//Returns output length
		int EndEncipher(const uint8_t* input, uint8_t* output, int length);

		//decipher data
		//return number of deciphered bytes given that 
		//this is the last block
		void Decipher(uint8_t* input, uint8_t* output, int length);

		//decipher end of stream data
		//return number of deciphered bytes
		//return -1 if encrypted data padding error was found
		int EndDecipher(uint8_t* input, uint8_t* output, int length);


		void GenerateIVRandomly(RNG& rng);
		static const int BlockSize = 16;
	protected:
		AES& aes;
		//key buffer
		uint8_t Key[32];
		//key length in bytes
		int keyLength;
		//iv
		uint8_t iv[BlockSize];
		uint64_t counter;
		//running key
		//uint8_t runningMask[16];

		//blockSize in bytes


	private:
		void processBlock(const uint8_t* input, uint8_t* output);

		void getCurrentKey(uint8_t* Ki);
	};
}
