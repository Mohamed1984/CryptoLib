#pragma once

#include "OutputStream.h"
#include <fstream>
#include <string>

namespace Amaan {
	class FileOutputStream :
		public virtual OutputStream, public virtual RandomAccessStream
	{
	public:
		FileOutputStream(std::wstring fileName);
		virtual ~FileOutputStream();

		// Inherited via OutputStream
		virtual void Reset() override;
		virtual int Write(const uint8_t * data, int length) override;
		void Close();

		// Inherited via OutputStream
		virtual bool EOS() override;

		// Inherited via OutputStream
		virtual uint64_t Seek(uint64_t offset, SEEK_OPTION options = Begining) override;
	private:
		std::basic_ofstream<uint8_t> file;
		std::wstring fileName;
	};
}
