#include "InputStream.h"
#include "OutputStream.h"

namespace Amaan {
	InputStream::InputStream()
	{
	}


	InputStream::~InputStream()
	{
	}

	InputStream & InputStream::operator >> (uint8_t & data)
	{
		Read(&data, 1);
		return *this;
	}

	InputStream & InputStream::operator >> (uint16_t & data)
	{
		Read((uint8_t*)&data, 2);
		return *this;
	}

	InputStream & InputStream::operator >> (uint32_t & data)
	{
		Read((uint8_t*)&data, 4);
		return *this;
	}

	InputStream & InputStream::operator >> (uint64_t & data)
	{
		Read((uint8_t*)&data, 8);
		return *this;
	}

	InputStream & InputStream::operator >> (float & data)
	{
		Read((uint8_t*)&data, sizeof(float));
		return *this;
	}

	InputStream & InputStream::operator >> (double & data)
	{
		Read((uint8_t*)&data, sizeof(double));
		return *this;
	}

	InputStream & InputStream::operator >> (wchar_t & data)
	{
		Read((uint8_t*)&data, sizeof(wchar_t));
		return (*this);
	}

	InputStream & InputStream::operator >> (bool & data)
	{
		uint8_t val;
		Read(&val, sizeof(uint8_t));
		data = val != 0;
		return (*this);
	}

	InputStream & InputStream::operator >> (OutputStream & data)
	{
		data << (*this);
		return (*this);
	}

	InputStream & InputStream::operator >> (std::string & data)
	{
		uint64_t size;
		(*this) >> size;
		data.resize(size);
		for (int i = 0; i < size; i++)
		{
			uint8_t ch;
			(*this) >> ch;
			data[i] = ch;
		}
		return (*this);
	}
}