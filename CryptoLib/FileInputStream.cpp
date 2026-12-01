#include "FileInputStream.h"

#include <codecvt>

namespace Amaan {
	FileInputStream::FileInputStream(std::wstring fileName)
	{
		this->fileName = fileName;
		
		file.open(fileName, std::ios::binary);

		if (file.fail())
			throw SecurityException(u8"فشلت عملية القراءة من الملف");
	}

	FileInputStream::~FileInputStream()
	{
		Close();
	}

	void FileInputStream::Reset()
	{
		file.clear();
		file.seekg(0);
	}

	int FileInputStream::Read(uint8_t * data, int len)
	{
		return file.read(data, len).gcount();
	}

	void FileInputStream::Close()
	{
		file.close();
	}

	bool FileInputStream::EOS()
	{
		file.peek();
		return file.eof() || !(file.good());
	}

	uint64_t FileInputStream::Seek(uint64_t offset, SEEK_OPTION options)
	{
		if (options == Begining)
		{
			file.seekg(offset, std::ios::beg);
		}
		else if (options == Current)
		{
			file.seekg(offset, std::ios::cur);
		}
		else
		{
			file.seekg(offset, std::ios::end);
		}
		return file.tellg();
	}
}