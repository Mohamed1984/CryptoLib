#include "OutputStream.h"
#include "InputStream.h"

#define BUFFER_SIZE (16*1024)

namespace Amaan {

	OutputStream::OutputStream()
	{
	}


	OutputStream::~OutputStream()
	{
	}

	OutputStream & OutputStream::operator<<(const uint8_t & data)
	{
		Write((uint8_t*)&data, 1);
		return *this;
	}

	OutputStream & OutputStream::operator<<(const uint16_t & data)
	{
		Write((uint8_t*)&data, 2);
		return *this;
	}

	OutputStream & OutputStream::operator<<(const uint32_t & data)
	{
		Write((uint8_t*)&data, 4);
		return *this;
	}

	OutputStream & OutputStream::operator<<(const uint64_t & data)
	{
		Write((uint8_t*)&data, 8);
		return *this;
	}

	OutputStream & OutputStream::operator<<(const float & data)
	{
		Write((uint8_t*)&data, sizeof(float));
		return *this;
	}

	OutputStream & OutputStream::operator<<(const double & data)
	{
		Write((uint8_t*)&data, sizeof(double));
		return *this;
	}

	OutputStream & OutputStream::operator<<(const wchar_t & data)
	{
		Write((const uint8_t*)&data, sizeof(wchar_t));
		return (*this);
	}

	OutputStream & OutputStream::operator<<(const bool & data)
	{
		uint8_t val = data ? 1 : 0;
		Write((const uint8_t*)&val, sizeof(uint8_t));
		return (*this);
	}

	OutputStream & OutputStream::operator<<(const char * data)
	{
		while (*data != '\0')
		{
			(*this) << *(uint8_t*)data;
			data++;
		}
		return (*this);
	}

	OutputStream & OutputStream::operator<<(InputStream& data)
	{
		uint8_t buffer[BUFFER_SIZE];
		int readBytes = 0;
		int writtenBytes = 0;
		do
		{
			readBytes = data.Read(buffer, BUFFER_SIZE);
			writtenBytes = Write(buffer, readBytes);
			if (writtenBytes != readBytes)
				throw StreamException(u8"حدث خطأ أثناء الكتابة إلى الوجهة");
		} while (readBytes == BUFFER_SIZE);
		return (*this);
	}

	OutputStream & OutputStream::operator<<(const std::string& data)
	{
		uint64_t size = data.size();
		(*this) << size;

		for (int i = 0; i < size; i++)
		{
			char ch = data[i];
			Write((const uint8_t*)&ch, sizeof(ch));
		}
		return (*this);
	}
}