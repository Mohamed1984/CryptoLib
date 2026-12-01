#pragma once
#include "../LongInteger.h"
#include <string>
#include <vector>
#include "../InputStream.h" 
#include "../OutputStream.h"
#include "../RNG.h"
#include "AsymmetricKey.h"


namespace Amaan {

	class SecureStore;

	typedef std::vector<uint8_t> CertificateSignature;

	//certificate version
	//currently only version 1 is present
	enum CERT_VERSION
	{
		V1 = 1
	};

	//algorithm used to sign the certificate
	enum SIGN_ALGORITHM
	{
		SHA3_512_RSA_1024 = 0x4567,
		SHA3_512_RSA_2048 = 0x1290,
		SHA3_512_RSA_3072 = 0x6741,
		SHA3_512_RSA_4096 = 0x2156
	};



	struct PublicKeyInfo
	{
		PublicKeyAlgorithm Algorithm;
		std::vector<uint32_t> n;
		std::vector<uint32_t> d;
		~PublicKeyInfo() {
			for (auto& e : n)
				e = 0;
			for (auto& e : d)
				e = 0;
		}
	};

	class Certificate
	{	
	public:
		const static int SerialNumberBitSize = 128;

		virtual ~Certificate();

		static Certificate GenerateNew(std::string OwnerTitle,
			std::string OwnerDetails, std::string Purpose,
			uint64_t FromTime, uint64_t ToTime,
			ASymmetricKey ownerKey, LongInteger<128> SerialNumber,
			RNG & rng);

		
		void SignMe(ASymmetricKey& signerKey, RNG& rng);

		bool VerifyMe() const;

		StreamConverter& GetEncryptorFromCertificate(RNG& rng) const;

		VerifierBase& GetVerifierFromCertificate() const;

		bool IsSelfSigned() const;

		bool operator < (const Certificate& other) const;

		//accessors
		CERT_VERSION getVersion();
		LongInteger<SerialNumberBitSize> getSerialNumber() const;
		std::string getOwnerTitle() const;
		std::string getOwnerDetails() const;
		std::string getPurpose() const;
		PublicKeyInfo getOwnerPublicKey() const;
		uint64_t getFromTime() const;
		uint64_t getToTime() const;


		PublicKeyInfo getIssuerPublicKey() const;

		SIGN_ALGORITHM getSigningAlgorithm() const;

		CertificateSignature getSignature() const;

		static Certificate Deserialize(InputStream& in);

		static Certificate Empty;
	private:
		CERT_VERSION Version;
		LongInteger<SerialNumberBitSize> SerialNumber;
		std::string OwnerTitle;
		std::string OwnerDetails;
		std::string Purpose;
		PublicKeyInfo OwnerPublicKey;

		//Validity
		//number of seconds from 1/1/2000 midnight
		uint64_t FromTime;
		uint64_t ToTime;

		//Issuer Data
		PublicKeyInfo IssuerPublicKey;
		//Siging algorithm
		SIGN_ALGORITHM SigningAlgorithm;

		CertificateSignature Signature;

		PublicKeyInfo GetKeyInfoFromKey(ASymmetricKey& key);

		SIGN_ALGORITHM GetSignAlgorithmFromKey(ASymmetricKey& key);

		Certificate();

		friend InputStream& operator >> (InputStream& in, Certificate& cert);
		friend OutputStream& operator << (OutputStream& out, const Certificate& cert);

		friend InputStream& operator >> (InputStream& in, PublicKeyInfo& key);
		friend OutputStream& operator << (OutputStream& out, const PublicKeyInfo& key);

		friend InputStream& operator >> (InputStream& in, SecureStore& store);

		friend OutputStream& operator << (OutputStream& out, SecureStore& store);
	};

	InputStream& operator >> (InputStream& in, Certificate& cert);
	OutputStream& operator << (OutputStream& out, const Certificate& cert);

	InputStream& operator >> (InputStream& in, PublicKeyInfo& key);
	OutputStream& operator << (OutputStream& out, const PublicKeyInfo& key);

}