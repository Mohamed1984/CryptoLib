#pragma once
#include "InputStream.h"
#include "OutputStream.h"

namespace Amaan {
	class MemoryStream :
		public virtual InputStream, public virtual OutputStream, public virtual RandomAccessStream
	{
	public:
		MemoryStream(uint8_t* data, int size, int fillSize = 0);
		virtual ~MemoryStream();

		//return EOS for read operations
		virtual bool EOS() override;
		virtual void Reset() override;
		virtual int Read(uint8_t * data, int len) override;

		// Inherited via OutputStream
		virtual int Write(const uint8_t * data, int length) override;

		int GetSize();

	protected:
		uint8_t* buffer;
		int bufferCapacity;
		int accessPointer;
		int size;

		// Inherited via InputStream
		virtual uint64_t Seek(uint64_t offset, SEEK_OPTION options = Begining) override;
	};

}