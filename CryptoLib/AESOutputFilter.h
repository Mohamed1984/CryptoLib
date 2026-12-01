#pragma once
#include "OutputStream.h"
#include "BlockCipher.h"

namespace Amaan {
	class AESOutputFilter :
		public OutputStream
	{
	public:
		AESOutputFilter(OutputStream& out, BlockCipher& cipher, RNG& rng);
		virtual ~AESOutputFilter();

		// Inherited via InputStream
		virtual bool EOS() override;
		virtual void Reset() override;
		virtual int Write(const uint8_t * data, int len) override;

		//flushes the data in buffers to output stream
		//make sure that output stream has enough room 
		virtual void Close();

	protected:
		OutputStream& out;
		BlockCipher& cipher;
		//the buffer of deciphered data
		uint8_t cipheredDataBuffer[BlockCipher::BlockSize];
		uint8_t rawDataBuffer[BlockCipher::BlockSize];
		int rawBufferSize;
		int cipheredBufferSize;

		RNG& randomGenerator;
		static const int BufferCapacity = BlockCipher::BlockSize;
	};
}
