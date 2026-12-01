#pragma once

#include "basic.h"
#include "Stream.h"
#include <string>
#include "LongInteger.h"
#include <vector>

namespace Amaan {
	class InputStream;

	class OutputStream :public virtual Stream
	{
	public:
		OutputStream();
		virtual ~OutputStream();

		virtual int Write(const uint8_t* data, int length) = 0;

		OutputStream& operator << (const uint8_t& data);
		OutputStream& operator << (const uint16_t& data);
		OutputStream& operator << (const uint32_t& data);
		OutputStream& operator << (const uint64_t& data);

		OutputStream& operator << (const float& data);
		OutputStream& operator << (const double& data);

		OutputStream& operator << (const wchar_t& data);

		OutputStream& operator << (const bool& data);

		OutputStream& operator << (const char* data);

		OutputStream& operator << (InputStream& data);

		OutputStream& operator << (const std::string& data);

		template<class T>
		OutputStream & operator << (const std::vector<T>& data)
		{
			uint64_t size = data.size();
			(*this) << size;

			for (int i = 0; i < size; i++)
			{
				(*this) << data[i];
			}
			return (*this);
		}

		template <int BitCount>
		OutputStream& operator << (const LongInteger<BitCount>& data)
		{
			uint8_t buffer[BitCount / 8];
			data.ToByteArray(buffer);
			Write(buffer, BitCount / 8);
			return *this;
		}
	};

}