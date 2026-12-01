#pragma once
#include <string> 
#include <vector>
#include "../InputStream.h"
#include "../OutputStream.h"
#include "../AES.h"


namespace Amaan {

	class SecureStore;

	enum SymmetricKeyEnum
	{
		AES_128_TYPE = 128, AES_256_TYPE = 256
	};

	class SymmetricKey
	{
	public:
		virtual ~SymmetricKey();

		static SymmetricKey GenerateNew(std::string title, std::string desc, RNG & rng, SymmetricKeyEnum keyType);

		AES& GetAESFromKey() const;

		bool operator<(const SymmetricKey& other) const;

		std::string getTitle() const;
		std::string getDescription() const;
		std::vector<uint8_t> getKey() const;

		static SymmetricKey Deserialize(InputStream& in);

		static SymmetricKey Empty;
	private:
		SymmetricKey();
		std::string Title;
		std::string Description;
		std::vector<uint8_t> Key;

		friend InputStream& operator >> (InputStream& in, SymmetricKey& key);
		friend OutputStream& operator << (OutputStream& out, const SymmetricKey& key);

		
		//friend InputStream& operator >> (InputStream& in, SecureStore& store);

		//friend OutputStream& operator << (OutputStream& out, SecureStore& store);
	};

	InputStream& operator >> (InputStream& in, SymmetricKey& key);
	OutputStream& operator << (OutputStream& out, const SymmetricKey& key);

}