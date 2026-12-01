#include "MemoryOutputStream.h"

MemoryOutputStream::MemoryOutputStream(uint8_t * buffer, int size)
{
	this->buffer = buffer;
	this->bufferSize = size;
	Reset();
}

MemoryOutputStream::~MemoryOutputStream()
{
}

void MemoryOutputStream::Reset()
{
	writePointer = 0;
}

int MemoryOutputStream::Write(const uint8_t * data, int length)
{
	if (bufferSize - writePointer >= length)
	{
		for (int i = 0; i < length; i++)
			buffer[writePointer + i] = data[i];

		writePointer += length;
		return length;
	}
	else
	{
		int remainingBytes = bufferSize - writePointer;

		for (int i = 0; i < remainingBytes; i++)
			buffer[writePointer + i] = data[i];

		writePointer += remainingBytes;
		return remainingBytes;
	}
}

bool MemoryOutputStream::EOS()
{
	return writePointer >= bufferSize;
}
