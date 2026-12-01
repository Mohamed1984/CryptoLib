#pragma once
#include "InputStream.h"
#include "BlockCipher.h"
namespace Amaan {
	class AESInputFilter :
		public InputStream
	{
	public:
		AESInputFilter(InputStream& in, BlockCipher& cipher);
		virtual ~AESInputFilter();

		// Inherited via InputStream
		virtual bool EOS() override;
		virtual void Reset() override;
		virtual int Read(uint8_t * data, int len) override;

		virtual void Close();

	protected:
		InputStream& in;
		BlockCipher& cipher;
		//the buffer of deciphered data
		uint8_t cipheredDataBuffer[BlockCipher::BlockSize];
		uint8_t decipheredDataBuffer[BlockCipher::BlockSize];
		int decipheredBufferSize;
		int cipheredBufferSize;

		static const int BufferCapacity = BlockCipher::BlockSize;

		//static const int CipheredBufferCapacity = BlockCipher::BlockSize;
	};

}