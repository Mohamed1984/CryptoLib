#pragma once

#include "basic.h"

namespace Amaan {
	class HashGenerator
	{
	public:
		HashGenerator();

		virtual void WriteData(uint8_t* data, int length) = 0;

		virtual void EndData() = 0;

		virtual void GetHashResult(uint8_t* result) = 0;

		virtual int GetHashResultCount() = 0;

		virtual ~HashGenerator();

		virtual void Reset() = 0;

	protected:
		//divides the input data to a blocks of fixed size
		//and applies processSegment on them
		//virtual void processData(uint8_t* data, int length,
		//	uint8_t* segmentBuffer, int segmentBufferSize,int segmentBufferCapacity);
		//virtual void processSegment() = 0;
	};
}
