#include "AESInputFilter.h"


namespace Amaan {
	AESInputFilter::AESInputFilter(InputStream & input, BlockCipher & blockCipher)
		:in(input), cipher(blockCipher)
	{
		Reset();
	}

	AESInputFilter::~AESInputFilter()
	{
		Close();
		for (int i = 0; i < BlockCipher::BlockSize; i++)
		{
			cipheredDataBuffer[i] = 0;
			decipheredDataBuffer[i] = 0;
		}
	}

	bool AESInputFilter::EOS()
	{
		if (in.EOS() == false)
			return false;

		//in.EOS() are true
		if (decipheredBufferSize != 0)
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

	void AESInputFilter::Reset()
	{
		uint8_t encIV[BlockCipher::BlockSize];
		in.Read(encIV, BlockCipher::BlockSize);
		cipher.SetEncipheredIV(encIV);
		cipher.Begin();
		decipheredBufferSize = 0;
		cipheredBufferSize = 0;
	}

	int AESInputFilter::Read(uint8_t * data, int len)
	{
		if (len < decipheredBufferSize)//requested data are already deciphered?
		{
			for (int i = 0; i < len; i++)
				data[i] = decipheredDataBuffer[i];
			//move data in data buffer backwards
			decipheredBufferSize = decipheredBufferSize - len;
			for (int i = 0; i < decipheredBufferSize; i++)
			{
				decipheredDataBuffer[i] = decipheredDataBuffer[len + i];
			}
			return len;
		}
		else
		{
			//copy whole deciphered data in deciphered data buffer to data
			for (int i = 0; i < decipheredBufferSize; i++)
			{
				data[i] = decipheredDataBuffer[i];
			}
			int fillDecipheredDataIndex = decipheredBufferSize;
			decipheredBufferSize = 0;
			//determine number of required buffer refills
			int refillCount = (len - fillDecipheredDataIndex) / BufferCapacity;
			int extraData = (len - fillDecipheredDataIndex) % BufferCapacity;

			//read new blocks in deciphered data buffer
			int readBytes = 0;
			for (int i = 0; i < refillCount; i++)
			{
				readBytes = in.Read(cipheredDataBuffer + cipheredBufferSize, BufferCapacity - cipheredBufferSize);

				if (readBytes + cipheredBufferSize < BufferCapacity)//if the ciphered buffer is not full
				{
					cipheredBufferSize += readBytes;
					return fillDecipheredDataIndex;
				}
				if (in.EOS() == false)//Is there more ciphered data for later reading
				{//if yes use decipher method
					//we should have the cipheredDataBuffer full now
					cipher.Decipher(cipheredDataBuffer, data + fillDecipheredDataIndex, BufferCapacity);
					fillDecipheredDataIndex += BufferCapacity;
				}
				else//if no used endDecipher method and stop
				{
					readBytes = cipher.EndDecipher(cipheredDataBuffer, data + fillDecipheredDataIndex, BufferCapacity);
					if (readBytes < 0)
						throw FormatException(u8"البيانات المشفرة تالفة أو أن المفتاح غير صحيح");
					fillDecipheredDataIndex += readBytes;
					cipheredBufferSize = 0;
					return fillDecipheredDataIndex;
				}
			}
			cipheredBufferSize = 0;//all ciphered data in buffer were deciphered
			//decipheredBufferSize=0; too !
			if (extraData > 0)
			{
				readBytes = in.Read(cipheredDataBuffer, BufferCapacity);
				if (readBytes < BufferCapacity)
				{
					cipheredBufferSize += readBytes;
					return fillDecipheredDataIndex;
				}
				if (in.EOS() == false)//Is there more ciphered data for later reading
				{//if yes use decipher method
				 //we should have the cipheredDataBuffer full now
					cipher.Decipher(cipheredDataBuffer, decipheredDataBuffer, BufferCapacity);

					//copy only the required data portion.
					for (int i = 0; i < extraData; i++)
					{
						data[fillDecipheredDataIndex + i] = decipheredDataBuffer[i];
					}
					//move the rest of data back
					for (int i = 0; i < BufferCapacity - extraData; i++)
					{
						decipheredDataBuffer[i] = decipheredDataBuffer[extraData + i];
					}
					decipheredBufferSize = BufferCapacity - extraData;
				}
				else//if no use endDecipher method and stop
				{
					readBytes = cipher.EndDecipher(cipheredDataBuffer, decipheredDataBuffer, BufferCapacity);
					if (readBytes < 0)
						throw FormatException(u8"البيانات المشفرة تالفة أو أن المفتاح غير صحيح");

					//the data to copy is the smaller of readBytes and extraData
					int dataToCopy = readBytes > extraData ? extraData : readBytes;
					//copy only the required data portion.
					for (int i = 0; i < dataToCopy; i++)
					{
						data[fillDecipheredDataIndex + i] = decipheredDataBuffer[i];
					}
					//move the rest of data back
					for (int i = 0; i < readBytes - dataToCopy; i++)
					{
						decipheredDataBuffer[i] = decipheredDataBuffer[dataToCopy + i];
					}
					decipheredBufferSize = readBytes > extraData ?
						readBytes - extraData : 0;

					fillDecipheredDataIndex += dataToCopy;
					cipheredBufferSize = 0;
					return fillDecipheredDataIndex;
				}
			}
			return len;
		}
	}

	void AESInputFilter::Close()
	{
	}
}