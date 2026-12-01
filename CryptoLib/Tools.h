#pragma once

#include "InputStream.h"
#include "OutputStream.h"

namespace Amaan {
	class Tools
	{
	public:
		Tools();
		~Tools();

		static void Base64Encode(InputStream& in,
			OutputStream& out);

		static void Base64Decode(InputStream& in,
			OutputStream& out);


	private:
		static void Base64Encode3Chars(uint8_t threeBytes[], uint8_t outFourChars[]);
	};
}