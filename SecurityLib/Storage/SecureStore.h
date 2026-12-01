#pragma once
#include "AsymmetricKey.h"
#include "SymmetricKey.h" 
#include "Certificate.h"
#include "../RNG.h"
#include <map>
#include <string>
#include <set>

namespace Amaan {

	class StoreCertificate {
	public:
		StoreCertificate(const Certificate& cert)
			:TheCertificate(cert),IsTrusted(false){
		}
		const Certificate TheCertificate;
		bool IsTrusted;
		bool operator<(const StoreCertificate& other) const
		{
			return TheCertificate < other.TheCertificate;
		}
	};

	class SecureStore
	{
	public:
		SecureStore();
		virtual ~SecureStore();

		void AddSymmetricKey(const SymmetricKey& key);
		void AddASymmetricKey(const ASymmetricKey& key);

		void AddCertificate(const Certificate& cert);

		//bool FindSymmetricKey(std::string Title, SymmetricKey& key) const;
		//bool FindASymmetricKey(std::string Title, ASymmetricKey& key) const;

		//std::vector<std::string> GetAllSymmetricKeyTitles() const;
		//std::vector<std::string> GetAllASymmetricKeyTitles() const;
		//std::vector<CertificateSignature> GetAllCertificatesSignature() const;

		const std::set<SymmetricKey>& GetAllSymmetricKeys() const;
		const std::set<ASymmetricKey>& GetAllASymmetricKeys() const;
		const std::set<StoreCertificate>& GetAllCertificates() const;

		void RemoveSymmetricKey(const SymmetricKey& key);
		void RemoveASymmetricKey(const ASymmetricKey& key);
		void RemoveCertificate(const Certificate& cert);

		//Find asymmetric key by its public key (specifically n)
		std::set<ASymmetricKey>::const_iterator FindASymmetricKey(const std::vector<uint32_t>& publicKey) const;
		std::vector<Certificate> FindCertificate(std::string OwnerTitle) const;
		
		
		std::set<StoreCertificate>::const_iterator FindCertificate(const CertificateSignature& Signature) const;
		
		std::vector<Certificate> GetCertificateByIssuer(const PublicKeyInfo& IssuerPublicKey) const;

		void MakeCertificateTrusted(const Certificate& cert, bool makeTrusted);

		bool IsCertificateTrusted(const Certificate& cert) const;

		LongInteger<128> GetSerialNumber();

		std::vector<Certificate> GetCertificateChain(const Certificate& cert);


		//verify its siging chain till the root 
		// verify there is trusted root
		bool VerifyCertificateTrustedRoot(const Certificate& cert) const;

		bool FindIssuerOfCertificate(const Certificate& thisCert, Certificate& result) const;

		//export the key in binary pem format
		void SerializeStandardASymmetricKey(const ASymmetricKey& key, OutputStream& out, RNG& rng);

		void SerializeStandardCertificate(const Certificate& cert, OutputStream& out,RNG& rng);
	
	private:
		std::set<SymmetricKey> symmetricKeys;
		std::set<ASymmetricKey> asymmetricKeys;
		std::set<StoreCertificate> certificateList;

		//std::set<CertificateSignature> trustedCertificates;

		//serial number generator
		LongInteger<128> serialNumberGenerator;

		friend InputStream& operator >> (InputStream& in, SecureStore& store);

		friend OutputStream& operator << (OutputStream& out, SecureStore& store);

		static const uint64_t uniqueIdentifier;

	};


	InputStream& operator >> (InputStream& in, SecureStore& store);

	OutputStream& operator << (OutputStream& out, SecureStore& store);

}