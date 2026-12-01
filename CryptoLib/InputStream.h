#pragma once

#include "basic.h"
#include "Stream.h"
#include "LongInteger.h"
#include <string>
#include <vector>

namespace Amaan {
	class OutputStream;

	class InputStream :
		public virtual Stream
	{
	public:
		InputStream();
		virtual ~InputStream();

		virtual int Read(uint8_t* data, int len) = 0;

		InputStream& operator >> (uint8_t& data);
		InputStream& operator >> (uint16_t& data);
		InputStream& operator >> (uint32_t& data);
		InputStream& operator >> (uint64_t& data);

		InputStream& operator >> (float& data);
		InputStream& operator >> (double& data);

		InputStream& operator >> (wchar_t& data);

		InputStream& operator >> (bool& data);

		InputStream& operator >> (OutputStream& data);

		InputStream& operator >> (std::string& data);

		template<class T>
		InputStream& operator >> (std::vector<T>& data)
		{
			uint64_t size;
			(*this) >> size;

			for (int i = 0; i < size; i++)
			{
				T e;
				(*this) >> e;
				data.push_back(e);
			}
			return (*this);
		}

		template <int BitCount>
		InputStream& operator >> (LongInteger<BitCount>& data)
		{
			uint8_t buffer[BitCount / 8];
			Read(buffer, BitCount / 8);
			data.FromByteArray(buffer);
			return *this;
		}

	};
}

