#include "basic.h"


namespace Amaan {
	SecurityException::SecurityException(std::string msg)
		:message(msg)
	{
	}

	const char* SecurityException::what() const noexcept
	{
		return message.c_str();
	}

	RSAEncryptionException::RSAEncryptionException(std::string msg) :SecurityException(msg)
	{
	}

	RSADecryptionException::RSADecryptionException(std::string msg) :
		SecurityException(msg)
	{
	}

	StoreException::StoreException(std::string msg) : SecurityException(msg)
	{

	}

	StoreItemAlreadyExistsException::StoreItemAlreadyExistsException(std::string msg) :
		StoreException(msg)
	{
	}

	LoginException::LoginException(std::string msg) :
		SecurityException(msg)
	{
	}

	StreamException::StreamException(std::string msg) :
		SecurityException(msg)
	{
	}

	FormatException::FormatException(std::string msg) :
		SecurityException(msg)
	{
	}

	IllegalVarietyException::IllegalVarietyException(std::string msg) :
		SecurityException(msg)
	{
	}

	SizeException::SizeException(std::string msg) :
		SecurityException(msg)
	{
	}
}
