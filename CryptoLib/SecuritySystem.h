#pragma once
#include "Storage\SecureStore.h"
#include "StreamConverter.h"

namespace Amaan {
	


	class SecuritySystem
	{
	public:
		SecuritySystem();
		virtual ~SecuritySystem();

		//provide 256-bit AES hash key
		void LoadStore(InputStream& in, uint8_t passwordHash[]);
		//provide 256 bit AES hash key
		void SaveStore(OutputStream& out, uint8_t passwordHash[], RNG& rng);

		/// Create self signed certificate
		Certificate CreateCertificate(std::string OwnerTitle,
			std::string OwnerDetails,
			std::string Purpose,
			uint64_t FromTime,
			uint64_t ToTime,
			ASymmetricKey ownerKey,
			RNG& rng);

		//Certificate SignCertificate(Certificate rawCertificate, std::string signerKeyTitle, RNG& rng);


		//verify the its digital signature
		//bool VerifyCertificate(const Certificate& cert) const;



		//bool VerifyCertificateTrusted(const Certificate& cert) const;


		
		//true once the store has been successfully loaded or saved
		bool IsStoreInitialized();
		SecureStore& GetStore();



	private:
		bool storeExists;
		SecureStore store;

	};
}
