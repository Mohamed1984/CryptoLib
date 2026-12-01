#include "DynamicMemoryStream.h"

#define INITIAL_BUFFER_SIZE	(4*1024)

namespace Amaan {
	DynamicMemoryStream::DynamicMemoryStream(int cap)
	{
		capacity = 0;
		buffer = nullptr;
		size = 0;
		if (cap > 0)
			Reserve(cap);
		else
			Reserve(INITIAL_BUFFER_SIZE);

		Reset();
	}

	DynamicMemoryStream::~DynamicMemoryStream()
	{
		for (int i = 0; i < capacity; i++)
			buffer[i] = 0;
		size = 0;
		delete[] buffer;
	}

	bool DynamicMemoryStream::EOS()
	{
		return accessPointer >= size;
	}

	void DynamicMemoryStream::Reset()
	{
		accessPointer = 0;
		size = 0;
	}

	int DynamicMemoryStream::Write(const uint8_t * data, int length)
	{
		Reserve(size + length);

		//now there is always room for new data
		for (int i = 0; i < length; i++)
			buffer[accessPointer + i] = data[i];

		accessPointer += length;
		size = size >= accessPointer ? size : accessPointer;
		return length;
	}

	uint64_t DynamicMemoryStream::Seek(uint64_t offset, SEEK_OPTION options)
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

	int DynamicMemoryStream::Read(uint8_t * data, int len)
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
			uint64_t readBytes = size - accessPointer;
			for (int i = 0; i < readBytes; i++)
			{
				data[i] = buffer[accessPointer + i];
			}
			accessPointer = size;
			return readBytes;
		}
	}

	uint64_t DynamicMemoryStream::GetSize()
	{
		return size;
	}




	void DynamicMemoryStream::Reserve(int newCapacity)
	{
		if (newCapacity <= capacity)
			return;
		if (newCapacity < 2 * capacity)
			newCapacity = 2 * capacity;

		uint8_t* newData = new uint8_t[newCapacity];
		//copy old data
		for (int i = 0; i < size; i++)
			newData[i] = buffer[i];
		delete[] buffer;
		buffer = newData;
		capacity = newCapacity;
	}
}