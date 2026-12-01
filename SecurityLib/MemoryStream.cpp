#include "MemoryStream.h"


namespace Amaan {
	MemoryStream::MemoryStream(uint8_t * data, int size, int fillSize)
	{
		this->buffer = data;
		this->bufferCapacity = size;
		this->size = fillSize;
		Reset();
	}

	MemoryStream::~MemoryStream()
	{
		for (int i = 0; i < size; i++)
			buffer[i] = 0;
	}

	bool MemoryStream::EOS()
	{
		return accessPointer >= size;
	}

	void MemoryStream::Reset()
	{
		accessPointer = 0;
	}

	int MemoryStream::Read(uint8_t * data, int len)
	{
		if (accessPointer + len <= size)
		{
			for (int i = 0; i < len; i++)
				data[i] = buffer[accessPointer + i];

			accessPointer += len;
			return len;
		}
		else//read partial data
		{
			int readBytes = size - accessPointer;
			for (int i = 0; i < readBytes; i++)
			{
				data[i] = buffer[accessPointer + i];
			}
			accessPointer = size;
			return readBytes;
		}
	}

	int MemoryStream::Write(const uint8_t * data, int length)
	{
		if (accessPointer + length <= bufferCapacity)
		{
			for (int i = 0; i < length; i++)
				buffer[accessPointer + i] = data[i];

			accessPointer += length;
			size = size >= accessPointer ? size : accessPointer;
			return length;
		}
		else//only write part of data
		{
			for (int i = 0; i < bufferCapacity - accessPointer; i++)
			{
				buffer[accessPointer + i] = data[i];
			}
			int writtenBytes = bufferCapacity - accessPointer;
			accessPointer = bufferCapacity;
			size = bufferCapacity;
			return writtenBytes;
		}
	}

	int MemoryStream::GetSize()
	{
		return size;
	}

	uint64_t MemoryStream::Seek(uint64_t offset, SEEK_OPTION options)
	{
		uint64_t newAccessPointer;
		if (options == Begining)
			newAccessPointer = offset;
		else if (options == Current)
			newAccessPointer = accessPointer + offset;
		else
			newAccessPointer = size;

		if (newAccessPointer < 0)
			newAccessPointer = 0;
		if (newAccessPointer > size)
			newAccessPointer = size;
		accessPointer = newAccessPointer;
		return accessPointer;
	}
}