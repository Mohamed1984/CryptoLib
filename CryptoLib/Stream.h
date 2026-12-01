#pragma once

#include "basic.h"

namespace Amaan {
	enum SEEK_OPTION
	{
		Begining, Current, End
	};


	class Stream
	{
	public:
		Stream();
		virtual ~Stream();

		//Returns true when End Of Stream is reached
		virtual bool EOS() = 0;
		//Reset the stream state and start from the begining
		virtual void Reset() = 0;
	};

	class RandomAccessStream
	{
		virtual uint64_t Seek(uint64_t offset, SEEK_OPTION options = Begining) = 0;

	};

}