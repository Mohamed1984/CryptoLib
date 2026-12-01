#include "MemoryInputStream.h"

MemoryInputStream::MemoryInputStream(uint8_t * data, int size)
{
	buffer = data;
	bufferSize = size;
	Reset();
}

MemoryInputStream::~MemoryInputStream()
{
}

void MemoryInputStream::Reset()
{
	readPointer = 0;

}

int MemoryInputStream::Read(uint8_t * data, int len)
{
	if (bufferSize - readPointer >= len)
	{
		for (int i = 0; i < len; i++)
			data[i] = buffer[readPointer + i];

		readPointer += len;
		return len;
	}
	else
	{
		int remainingBytes = bufferSize - readPointer;

		for (int i = 0; i < remainingBytes; i++)
			data[i] = buffer[readPointer + i];

		readPointer += remainingBytes;
		return remainingBytes;
	}
	return 0;
}

bool MemoryInputStream::EOS()
{
	return readPointer >= bufferSize;
}
