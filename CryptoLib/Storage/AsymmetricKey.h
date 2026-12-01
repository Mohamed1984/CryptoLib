#pragma once
#include <string>
#include <vector>
#include "../RSA.h"
#include "../InputStream.h" 
#include "../OutputStream.h"
#include "../StreamConverter.h"


namespace Amaan {
	//we encode each public key algorithm by its bit count !
	enum PublicKeyAlgorithm
	{
		RSA512 = 512,
		RSA1024 = 1024,
		RSA2048 = 2048,
		RSA3072 = 3072,
		RSA4096 = 4096
	};


	class VerifierBase;

	class SecureStore;


	class ASymmetricKey
	{
	public:
		
		virtual ~ASymmetricKey();

		static ASymmetricKey GenerateNew(std::string title, std::string desc,
			RNG & rng, PublicKeyAlgorithm keyType,bool generateShortExponent=true);

		bool operator<(const ASymmetricKey& other) const;

		//void setN(std::vector<uint32_t>& n);
		//void setD(std::vector<uint32_t>& d);
		//void setP(std::vector<uint32_t>& p);
		//void setQ(std::vector<uint32_t>& q);

		std::string getTitle() const;

		std::string getDescription() const;

		std::vector<uint32_t> getN() const;

		std::vector<uint32_t> getD() const;

		std::vector<uint32_t> getP() const;

		std::vector<uint32_t> getQ() const;

		PublicKeyAlgorithm getPublicKeyAlgorithm() const;

		StreamConverter& GetEncryptorFromKey(RNG& rng) const;
		StreamConverter& GetDecryptorFromKey() const;
		StreamConverter& GetSignerFromKey(RNG& rng) const;
		VerifierBase& GetVerifierFromKey() const;

		static ASymmetricKey Deserialize(InputStream& in);

		static ASymmetricKey Empty;
	private:
		ASymmetricKey();

		std::string Title;
		std::string Description;

		std::vector<uint32_t> n;
		std::vector<uint32_t> d;
		std::vector<uint32_t> p;
		std::vector<uint32_t> q;
		PublicKeyAlgorithm algorithm;
		//returns expected key length in bytes
		int getKeyLength();
		friend InputStream& operator >> (InputStream& in, ASymmetricKey& key);
		friend OutputStream& operator << (OutputStream& out, const ASymmetricKey& key);

		friend InputStream& operator >> (InputStream& in, SecureStore& store);

		friend OutputStream& operator << (OutputStream& out, SecureStore& store);
	};

	InputStream& operator >> (InputStream& in, ASymmetricKey& key);
	OutputStream& operator << (OutputStream& out, const ASymmetricKey& key);

}