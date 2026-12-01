#include "FileOutputStream.h"


namespace Amaan {
	FileOutputStream::FileOutputStream(std::wstring fileName)
	{
		this->fileName = fileName;
		file.open(fileName, std::ios::binary);
		if (file.fail())
			throw SecurityException(u8"لا يمكن الكتابة في الملف");
	}

	FileOutputStream::~FileOutputStream()
	{
		Close();
	}

	void FileOutputStream::Reset()
	{
		file.clear();
		file.seekp(0);
	}

	int FileOutputStream::Write(const uint8_t * data, int length)
	{
		//static int ab = 0;
		//ab += length;
		file.write(data, length);
		//file.flush();
		return length;
	}

	void FileOutputStream::Close()
	{
		file.close();
	}

	bool FileOutputStream::EOS()
	{
		return file.eof();
	}

	uint64_t FileOutputStream::Seek(uint64_t offset, SEEK_OPTION options)
	{
		if (options == Begining)
		{
			file.seekp(offset, std::ios::beg);
		}
		else if (options == Current)
		{
			file.seekp(offset, std::ios::cur);
		}
		else
		{
			file.seekp(offset, std::ios::end);
		}
		return file.tellp();
	}
}