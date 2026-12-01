#include "AESCipherConverter.h"
#include "AESOutputFilter.h"

namespace Amaan {
	AESCipherConverter::AESCipherConverter(BlockCipher & b, RNG & rng)
		:AESConverter(b), random(rng)
	{
	}

	AESCipherConverter::~AESCipherConverter()
	{

	}

	void AESCipherConverter::operator()(InputStream & in, OutputStream & out)
	{
		AESOutputFilter o(out, cipher, random);
		o << in;
		o.Close();
	}
}