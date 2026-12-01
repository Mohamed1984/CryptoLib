#include "AESOutputFilter.h"
#include <cassert>

namespace Amaan {
	AESOutputFilter::AESOutputFilter(OutputStream & output, BlockCipher & blockCipher, RNG & rng)
		:out(output), cipher(blockCipher), randomGenerator(rng)
	{
		Reset();
	}

	AESOutputFilter::~AESOutputFilter()
	{
		Close();
		for (int i = 0; i < BlockCipher::BlockSize; i++)
		{
			cipheredDataBuffer[i] = 0;
			rawDataBuffer[i] = 0;
		}
	}

	bool AESOutputFilter::EOS()
	{
		if (out.EOS() == false)
			return false;

		//in.EOS() are true
		if (rawBufferSize != 0)
			return false;

		if (cipheredBufferSize == BufferCapacity)
			return false;

		//there are two possibilities now
		//1.ciphered buffer is empty
		//2.ciphered buffer is partially full
		//we will assume the second case as EOS and consider the rest data as
		//junk data
		return true;
	}

	void AESOutputFilter::Reset()
	{
		cipher.GenerateIVRandomly(randomGenerator);

		uint8_t encIV[BlockCipher::BlockSize];
		cipher.GetEncipheredIV(encIV);
		out.Write(encIV, BlockCipher::BlockSize);
		cipher.Begin();
		rawBufferSize = 0;
		cipheredBufferSize = 0;
	}

	int AESOutputFilter::Write(const uint8_t * data, int len)
	{
		//write data in ciphered data buffer
		int writtenBytes = out.Write(cipheredDataBuffer, cipheredBufferSize);
		if (writtenBytes < cipheredBufferSize)
		{
			for (int i = 0; i < cipheredBufferSize - writtenBytes; i++)
			{
				cipheredDataBuffer[i] = cipheredDataBuffer[i + writtenBytes];
			}
			cipheredBufferSize = cipheredBufferSize - writtenBytes;
			return 0;//none of the provided data was written
		}
		//all previous data was written
		cipheredBufferSize = 0;
		if (len + rawBufferSize < BufferCapacity)//rawBufferSize will not be full
		{
			for (int i = 0; i < len; i++)
				rawDataBuffer[rawBufferSize + i] = data[i];
			rawBufferSize = rawBufferSize + len;
			return len;
		}
		else
		{
			//complete rawDataBuffer
			for (int i = 0; i < BufferCapacity - rawBufferSize; i++)
			{
				rawDataBuffer[rawBufferSize + i] = data[i];
			}
			//encipher the data in dataBuffer
			cipher.Encipher(rawDataBuffer, cipheredDataBuffer, BufferCapacity);
			int writtenBytes = out.Write(cipheredDataBuffer, BufferCapacity);
			if (writtenBytes < BufferCapacity)
			{//not all data was written
				//move data in ciphered buffer back
				for (int i = 0; i < BufferCapacity - writtenBytes; i++)
					cipheredDataBuffer[i] = cipheredDataBuffer[writtenBytes + i];
				cipheredBufferSize = BufferCapacity - writtenBytes;
				return writtenBytes;
			}
			//now all data in cipher buffer and data buffer is written
			cipheredBufferSize = 0;


			//index of raw data to be written
			int fillRawDataIndex = BufferCapacity - rawBufferSize;
			rawBufferSize = 0;

			//determine number of required buffer refills
			int refillCount = (len - fillRawDataIndex) / BufferCapacity;
			int extraData = (len - fillRawDataIndex) % BufferCapacity;

			//write data blocks
			for (int i = 0; i < refillCount; i++)
			{
				cipher.Encipher(data + fillRawDataIndex, cipheredDataBuffer, BufferCapacity);

				writtenBytes = out.Write(cipheredDataBuffer, BufferCapacity);

				if (writtenBytes < BufferCapacity)//no room for all ciphered data
				{
					for (int i = 0; i < BufferCapacity - writtenBytes; i++)
					{
						cipheredDataBuffer[i] = cipheredDataBuffer[i + writtenBytes];
					}
					cipheredBufferSize = BufferCapacity - writtenBytes;
					//the count of raw data absorbed
					return fillRawDataIndex + BufferCapacity;
				}
				fillRawDataIndex += BufferCapacity;
			}
			cipheredBufferSize = 0;//all ciphered data was written
			rawBufferSize = 0;

			if (extraData > 0)
			{
				//copy extra data to rawDataBuffer
				for (int i = 0; i < extraData; i++)
				{
					rawDataBuffer[i] = data[fillRawDataIndex + i];
				}
				rawBufferSize = extraData;
			}
			return len;
		}
	}

	void AESOutputFilter::Close()
	{
		//if the filter is already closed
		if (rawBufferSize < 0)
			return;
		//write the remaining data in rawDatBuffer and cipheredDataBuffer
		//whenever possible
		int writtenBytes = out.Write(cipheredDataBuffer, cipheredBufferSize);
		if (writtenBytes < cipheredBufferSize)//output stream can't receive more!
			throw StreamException(u8"حدث خطأ أثناء الكتابة إلى الوجهة");

		//Encipher the data in rawDataBuffer
		if (rawBufferSize < BufferCapacity)
		{
			int processedCount = cipher.EndEncipher(rawDataBuffer, cipheredDataBuffer, rawBufferSize);
			writtenBytes = out.Write(cipheredDataBuffer, processedCount);
			if (writtenBytes < processedCount)//output stream can't receive more!
				throw StreamException(u8"حدث خطأ أثناء الكتابة إلى الوجهة");
		}
		else//rawBufferSize = BufferCapacity
		{
			//write the ciphered data in two stages
			//first stage
			cipher.Encipher(rawDataBuffer, cipheredDataBuffer, BufferCapacity);
			writtenBytes = out.Write(cipheredDataBuffer, BufferCapacity);
			if (writtenBytes < BufferCapacity)//output stream can't receive more!
				throw StreamException(u8"حدث خطأ أثناء الكتابة إلى الوجهة");

			//second stage
			//form padding and trailer data
			int processedCount = cipher.EndEncipher(rawDataBuffer, cipheredDataBuffer, 0);
			assert(processedCount <= BufferCapacity);
			writtenBytes = out.Write(cipheredDataBuffer, processedCount);
			if (writtenBytes < processedCount)//output stream can't receive more!
				throw StreamException(u8"حدث خطأ أثناء الكتابة إلى الوجهة");
		}
		rawBufferSize = -1;
		cipheredBufferSize = 0;
	}
}