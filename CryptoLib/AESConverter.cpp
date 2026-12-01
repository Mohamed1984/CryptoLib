#include "AESConverter.h"

namespace Amaan {
	AESConverter::AESConverter(BlockCipher & b) :cipher(b)
	{
	}

	AESConverter::~AESConverter()
	{
	}
}