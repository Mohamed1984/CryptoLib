#pragma once

#include <string>
#include <cstdint>


namespace Amaan {

	class SecurityException :public std::exception
	{
	public:
		SecurityException(std::string msg);

		//UTF-8 message; overrides std::exception::what so it is also
		//visible when the exception is caught as std::exception
		const char* what() const noexcept override;

	private:
		std::string message;
	};

	class RSAEncryptionException :public SecurityException
	{
	public:
		RSAEncryptionException(std::string msg);
	};

	class RSADecryptionException :public SecurityException
	{
	public:
		RSADecryptionException(std::string msg);
	};

	class StoreException :public SecurityException
	{
	public:
		StoreException(std::string msg);
	};

	class StoreItemAlreadyExistsException :public StoreException
	{
	public:
		StoreItemAlreadyExistsException(std::string msg);
	};

	class LoginException :public SecurityException
	{
	public:
		LoginException(std::string msg);
	};

	class StreamException :public SecurityException
	{
	public:
		StreamException(std::string msg);
	};

	class FormatException :public SecurityException
	{
	public:
		FormatException(std::string msg);
	};

	class IllegalVarietyException :public SecurityException
	{
	public:
		IllegalVarietyException(std::string msg);
	};

	class SizeException :public SecurityException
	{
	public:
		SizeException(std::string msg);
	};

	class PRNGException :public SecurityException
	{
	public:
		PRNGException(std::string msg)
			:SecurityException(msg)
		{

		}
	};
}