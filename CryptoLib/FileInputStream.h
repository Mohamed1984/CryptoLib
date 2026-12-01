#pragma once

#include "InputStream.h"
#include <fstream>
#include <string>

namespace Amaan {
	class FileInputStream :
		public virtual InputStream, public virtual RandomAccessStream
	{
	public:
		FileInputStream(std::wstring fileName);
		virtual ~FileInputStream();

		// Inherited via InputStream
		virtual void Reset() override;
		virtual int Read(uint8_t * data, int len) override;
		uint64_t Seek(uint64_t offset, SEEK_OPTION options = Begining);
		void Close();

		// Inherited via InputStream
		virtual bool EOS() override;

	private:
		std::basic_ifstream<uint8_t> file;
		std::wstring fileName;
	};

}