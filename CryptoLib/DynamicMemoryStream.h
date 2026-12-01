#pragma once
#include "OutputStream.h"
#include "InputStream.h"

namespace Amaan {
	class DynamicMemoryStream :
		public virtual OutputStream, public virtual InputStream, public virtual RandomAccessStream
	{
	public:
		DynamicMemoryStream(int capacity = 0);
		virtual ~DynamicMemoryStream();

		//returns End of stream for input stream
		virtual bool EOS() override;
		virtual void Reset() override;
		virtual int Write(const uint8_t * data, int length) override;
		// Inherited via InputStream
		virtual int Read(uint8_t * data, int len) override;

		virtual uint64_t Seek(uint64_t offset, SEEK_OPTION options = Begining) override;

		uint64_t GetSize();

		void Reserve(int newCapacity);
	protected:
		uint8_t* buffer;
		uint64_t capacity;
		uint64_t size;
		uint64_t accessPointer;


	};
}
