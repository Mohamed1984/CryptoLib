#include "SecuritySystem.h"
#include "AES_128.h"
#include "AES_256.h"
#include "KeyPairGenerator.h"
#include "AESInputFilter.h"
#include "AESOutputFilter.h"
#include "basic.h"
#include <set>


namespace Amaan {
	SecuritySystem::SecuritySystem()
	{
		storeExists = false;
	}


	SecuritySystem::~SecuritySystem()
	{
	}

	void SecuritySystem::LoadStore(InputStream & in, uint8_t passwordHash[])
	{
		AES_256 aes;
		aes.SetKey(passwordHash);
		BlockCipher cipher(aes);
		AESInputFilter filter(in, cipher);
		filter >> store;
		filter.Close();

		storeExists = true;
	}

	void SecuritySystem::SaveStore(OutputStream & out, uint8_t passwordHash[], RNG& rng)
	{

		AES_256 aes;
		aes.SetKey(passwordHash);
		BlockCipher cipher(aes);
		AESOutputFilter filter(out, cipher, rng);
		filter << store;
		filter.Close();

		storeExists = true;
	}

	Certificate SecuritySystem::CreateCertificate(std::string OwnerTitle, std::string OwnerDetails, std::string Purpose, uint64_t FromTime, uint64_t ToTime, ASymmetricKey ownerKey, RNG & rng)
	{
		return Certificate::GenerateNew(OwnerTitle, OwnerDetails,
			Purpose, FromTime, ToTime, ownerKey,
			store.GetSerialNumber(), rng);
	}

	/*Certificate SecuritySystem::SignCertificate(Certificate rawCertificate, std::string signerKeyTitle, RNG& rng)
	{
		ASymmetricKey issuerKey;
		if (store.FindASymmetricKey(signerKeyTitle, issuerKey) == false)
			throw SecurityException(u8"������� ������ ��� �����");

		Certificate cert;
		cert = rawCertificate;
		cert.SignMe(issuerKey, rng);

		return cert;
	}




	bool SecuritySystem::VerifyCertificate(const Certificate& cert) const
	{
		return cert.VerifyMe();
	}


	bool SecuritySystem::VerifyCertificateTrusted(const Certificate& cert) const
	{
		return  store.IsCertificateTrusted(cert.OwnerPublicKey);
	}*/


	/*SymmetricKey SecuritySystem::GenerateSymmetricKey(std::string Title, std::string description, RNG & rng, SymmetricKeyEnum keyType)
	{
		SymmetricKey key;
		key.Title = Title;
		key.Description = description;

		switch (keyType)
		{
		case AES_128_TYPE:
		{
			uint8_t keyBytes[128 / 8];
			rng.GenerateRandomBytes(keyBytes, 128 / 8);
			key.Key.resize(128 / 8);
			for (int i = 0; i < 128 / 8; i++)
			{
				key.Key[i] = keyBytes[i];
			}
		}
		break;
		case AES_256_TYPE:
		{
			uint8_t keyBytes[256 / 8];
			rng.GenerateRandomBytes(keyBytes, 256 / 8);
			key.Key.resize(256 / 8);
			for (int i = 0; i < 256 / 8; i++)
			{
				key.Key[i] = keyBytes[i];
			}
		}
		break;
		default:
			throw IllegalVarietyException(u8"����� ������� ������� ������ ��� �����");
		}
		return key;
	}

	ASymmetricKey SecuritySystem::GenerateASymmetricKey(std::string Title, std::string description, RNG & rng, PublicKeyAlgorithm keyType)
	{
		ASymmetricKey key;


		switch (keyType)
		{
			/*case RSA512:
			{
				KeyPairGenerator<512> gen;
				gen.GenerateKeys(rng);
				auto publicKey = gen.GetPublicKey();
				auto privateKey = gen.GetPrivateKey();

				key.n = (std::vector<uint32_t>)publicKey.n;
				key.d = (std::vector<uint32_t>)publicKey.d;
				key.p = (std::vector<uint32_t>)privateKey.p;
				key.q = (std::vector<uint32_t>)privateKey.q;
			}
			break;
		case RSA1024:
		{
			key = ASymmetricKey(RSA1024);
			KeyPairGenerator<1024> gen;
			gen.GenerateKeys(rng);
			auto publicKey = gen.GetPublicKey();
			auto privateKey = gen.GetPrivateKey();

			std::vector<uint32_t> n = (std::vector<uint32_t>)publicKey.n;
			std::vector<uint32_t> d = (std::vector<uint32_t>)publicKey.d;
			std::vector<uint32_t> p = (std::vector<uint32_t>)privateKey.p;
			std::vector<uint32_t> q = (std::vector<uint32_t>)privateKey.q;

			key.setN(n);
			key.setD(d);
			key.setP(p);
			key.setQ(q);
		}
		break;
		case RSA2048:
		{
			key = ASymmetricKey(RSA2048);
			KeyPairGenerator<2048> gen;
			gen.GenerateKeys(rng);
			auto publicKey = gen.GetPublicKey();
			auto privateKey = gen.GetPrivateKey();

			std::vector<uint32_t> n = (std::vector<uint32_t>)publicKey.n;
			std::vector<uint32_t> d = (std::vector<uint32_t>)publicKey.d;
			std::vector<uint32_t> p = (std::vector<uint32_t>)privateKey.p;
			std::vector<uint32_t> q = (std::vector<uint32_t>)privateKey.q;


			key.setN(n);
			key.setD(d);
			key.setP(p);
			key.setQ(q);
		}
		break;
		case RSA3072:
		{
			key = ASymmetricKey(RSA3072);
			KeyPairGenerator<3072> gen;
			gen.GenerateKeys(rng);
			auto publicKey = gen.GetPublicKey();
			auto privateKey = gen.GetPrivateKey();

			std::vector<uint32_t> n = (std::vector<uint32_t>)publicKey.n;
			std::vector<uint32_t> d = (std::vector<uint32_t>)publicKey.d;
			std::vector<uint32_t> p = (std::vector<uint32_t>)privateKey.p;
			std::vector<uint32_t> q = (std::vector<uint32_t>)privateKey.q;

			key.setN(n);
			key.setD(d);
			key.setP(p);
			key.setQ(q);
		}
		break;
		case RSA4096:
		{
			key = ASymmetricKey(RSA4096);
			KeyPairGenerator<4096> gen;
			gen.GenerateKeys(rng);
			auto publicKey = gen.GetPublicKey();
			auto privateKey = gen.GetPrivateKey();

			std::vector<uint32_t> n = (std::vector<uint32_t>)publicKey.n;
			std::vector<uint32_t> d = (std::vector<uint32_t>)publicKey.d;
			std::vector<uint32_t> p = (std::vector<uint32_t>)privateKey.p;
			std::vector<uint32_t> q = (std::vector<uint32_t>)privateKey.q;

			key.setN(n);
			key.setD(d);
			key.setP(p);
			key.setQ(q);
		}
		break;
		default:
			throw IllegalVarietyException(u8"����� ������� ������� ������� ��� �����");
		}
		key.Title = Title;
		key.Description = description;
		return key;
	}*/

	bool SecuritySystem::IsStoreInitialized()
	{
		return storeExists;
	}

	SecureStore& SecuritySystem::GetStore()
	{
		return store;
	}

}