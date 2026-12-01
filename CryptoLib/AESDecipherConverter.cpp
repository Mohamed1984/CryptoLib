#include "AESDecipherConverter.h"
#include "AESInputFilter.h"


namespace Amaan {
	AESDecipherConverter::AESDecipherConverter(BlockCipher & b) :AESConverter(b)
	{
	}

	AESDecipherConverter::~AESDecipherConverter()
	{
	}

	void AESDecipherConverter::operator()(InputStream & in, OutputStream & out)
	{
		AESInputFilter i(in, cipher);
		i >> out;
		i.Close();
	}
}