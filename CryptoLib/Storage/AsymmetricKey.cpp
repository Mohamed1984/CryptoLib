#include "AsymmetricKey.h"

#include "../RSAEncryptionConverter.h"
#include "../RSADecryptionConverter.h" 
#include "../Signer.h"
#include "../Verifier.h"
#include "Certificate.h"
#include "../basic.h"

namespace Amaan {

	ASymmetricKey ASymmetricKey::Empty;

	ASymmetricKey::ASymmetricKey()
	{
	}

	

	ASymmetricKey::~ASymmetricKey()
	{
		Title = "";
		Description = "";
		for (auto& e : n)
			e = 0;
		for (auto& e : d)
			e = 0;
		for (auto& e : p)
			e = 0;
		for (auto& e : q)
			e = 0;
	}

	ASymmetricKey ASymmetricKey::GenerateNew(std::string title, std::string desc, RNG & rng, PublicKeyAlgorithm keyType, bool generateShortExponent)
	{
		ASymmetricKey key;
		key.algorithm = keyType;

		switch (keyType)
		{
		case RSA1024:
		{
			KeyPairGenerator<1024> gen;
			gen.GenerateKeys(rng,generateShortExponent);
			auto publicKey = gen.GetPublicKey();
			auto privateKey = gen.GetPrivateKey();

			key.n = (std::vector<uint32_t>)publicKey.n;
			key.d = (std::vector<uint32_t>)publicKey.d;
			key.p = (std::vector<uint32_t>)privateKey.p;
			key.q = (std::vector<uint32_t>)privateKey.q;
		}
		break;
		case RSA2048:
		{
			KeyPairGenerator<2048> gen;
			gen.GenerateKeys(rng, generateShortExponent);
			auto publicKey = gen.GetPublicKey();
			auto privateKey = gen.GetPrivateKey();

			key.n = (std::vector<uint32_t>)publicKey.n;
			key.d = (std::vector<uint32_t>)publicKey.d;
			key.p = (std::vector<uint32_t>)privateKey.p;
			key.q = (std::vector<uint32_t>)privateKey.q;
		}
		break;
		case RSA3072:
		{
			KeyPairGenerator<3072> gen;
			gen.GenerateKeys(rng, generateShortExponent);
			auto publicKey = gen.GetPublicKey();
			auto privateKey = gen.GetPrivateKey();

			key.n = (std::vector<uint32_t>)publicKey.n;
			key.d = (std::vector<uint32_t>)publicKey.d;
			key.p = (std::vector<uint32_t>)privateKey.p;
			key.q = (std::vector<uint32_t>)privateKey.q;
		}
		break;
		case RSA4096:
		{
			KeyPairGenerator<4096> gen;
			gen.GenerateKeys(rng, generateShortExponent);
			auto publicKey = gen.GetPublicKey();
			auto privateKey = gen.GetPrivateKey();

			key.n = (std::vector<uint32_t>)publicKey.n;
			key.d = (std::vector<uint32_t>)publicKey.d;
			key.p = (std::vector<uint32_t>)privateKey.p;
			key.q = (std::vector<uint32_t>)privateKey.q;
		}
		break;
		default:
			throw IllegalVarietyException(u8"الحجم المطلوب للمفتاح الثنائي غير معلوم");
		}
		key.Title = title;
		key.Description = desc;
		return key;
	}


	bool ASymmetricKey::operator<(const ASymmetricKey & other) const
	{
		return n < other.n;
	}

	/*void ASymmetricKey::setN(std::vector<uint32_t>& n)
	{
		auto thisSize = this->getKeyLength() / 4;
		auto nSize = n.size();
		if (n.size() > this->getKeyLength() / 4)
			throw SizeException(u8"حجم ن الخاصة بالمفتاح الثنائي غير سليم");

		this->n = n;
	}
	void ASymmetricKey::setD(std::vector<uint32_t>& d)
	{
		if (d.size() > this->getKeyLength() / 4)
			throw SizeException(u8"حجم د الخاصة المفتاح الثنائي غير سليم");
		this->d = d;
	}
	void ASymmetricKey::setP(std::vector<uint32_t>& p)
	{
		if (p.size() > this->getKeyLength() / 4)
			throw SizeException(u8"حجم ب الخاصة المفتاح الثنائي غير سليم");
		this->p = p;
	}
	void ASymmetricKey::setQ(std::vector<uint32_t>& q)
	{
		if (q.size() > this->getKeyLength() / 4)
			throw SizeException(u8"حجم ك الخاصة المفتاح الثنائي غير سليم");
		this->q = q;
	}*/


	std::string ASymmetricKey::getTitle() const
	{
		return Title;
	}

	std::string ASymmetricKey::getDescription() const
	{
		return Description;
	}

	std::vector<uint32_t> ASymmetricKey::getN() const
	{
		return n;
	}

	std::vector<uint32_t> ASymmetricKey::getD() const
	{
		return d;
	}

	std::vector<uint32_t> ASymmetricKey::getP() const
	{
		return p;
	}

	std::vector<uint32_t> ASymmetricKey::getQ() const
	{
		return q;
	}

	PublicKeyAlgorithm ASymmetricKey::getPublicKeyAlgorithm() const
	{
		return algorithm;
	}

	StreamConverter & ASymmetricKey::GetEncryptorFromKey(RNG& rng) const
	{

		switch (algorithm)
		{
		case RSA512:
		{
			RSAEncryptionConverter<512>* conv = new RSAEncryptionConverter<512>(rng);
			PublicKey<512> pk;
			pk.n = n;
			pk.d = d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA1024:
		{
			RSAEncryptionConverter<1024>* conv = new RSAEncryptionConverter<1024>(rng);
			PublicKey<1024> pk;
			pk.n = n;
			pk.d = d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA2048:
		{
			RSAEncryptionConverter<2048>* conv = new RSAEncryptionConverter<2048>(rng);
			PublicKey<2048> pk;
			pk.n = n;
			pk.d = d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA3072:
		{
			RSAEncryptionConverter<3072>* conv = new RSAEncryptionConverter<3072>(rng);
			PublicKey<3072> pk;
			pk.n = n;
			pk.d = d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA4096:
		{
			RSAEncryptionConverter<4096>* conv = new RSAEncryptionConverter<4096>(rng);
			PublicKey<4096> pk;
			pk.n = n;
			pk.d = d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		default:
			throw SecurityException(u8"سعة المفتاح غير معرفة");
		}
	}

	StreamConverter & ASymmetricKey::GetDecryptorFromKey() const
	{
		switch (algorithm)
		{
		case RSA512:
		{
			RSADecryptionConverter<512>* conv = new RSADecryptionConverter<512>();
			PublicKey<512> pk;
			pk.n = n;
			pk.d = d;
			PrivateKey<512> ppk;
			ppk.p = p;
			ppk.q = q;
			conv->SetParameters(pk, ppk);
			return *conv;
		}
		break;
		case RSA1024:
		{
			RSADecryptionConverter<1024>* conv = new RSADecryptionConverter<1024>();
			PublicKey<1024> pk;
			pk.n = n;
			pk.d = d;
			PrivateKey<1024> ppk;
			ppk.p = p;
			ppk.q = q;
			conv->SetParameters(pk, ppk);
			return *conv;
		}
		break;
		case RSA2048:
		{
			RSADecryptionConverter<2048>* conv = new RSADecryptionConverter<2048>();
			PublicKey<2048> pk;
			pk.n = n;
			pk.d = d;
			PrivateKey<2048> ppk;
			ppk.p = p;
			ppk.q = q;
			conv->SetParameters(pk, ppk);
			return *conv;
		}
		break;
		case RSA3072:
		{
			RSADecryptionConverter<3072>* conv = new RSADecryptionConverter<3072>();
			PublicKey<3072> pk;
			pk.n = n;
			pk.d = d;
			PrivateKey<3072> ppk;
			ppk.p = p;
			ppk.q = q;
			conv->SetParameters(pk, ppk);
			return *conv;
		}
		break;
		case RSA4096:
		{
			RSADecryptionConverter<4096>* conv = new RSADecryptionConverter<4096>();
			PublicKey<4096> pk;
			pk.n = n;
			pk.d = d;
			PrivateKey<4096> ppk;
			ppk.p = p;
			ppk.q = q;
			conv->SetParameters(pk, ppk);
			return *conv;
		}
		break;
		default:
			throw SecurityException(u8"سعة المفتاح غير معرفة");
		}
	}

	StreamConverter & ASymmetricKey::GetSignerFromKey(RNG& rng) const
	{
		switch (algorithm)
		{

		case RSA1024:
		{
			Signer<1024>* conv = new Signer<1024>(rng);
			PublicKey<1024> pk;
			pk.n = n;
			pk.d = d;
			PrivateKey<1024> ppk;
			ppk.p = p;
			ppk.q = q;
			conv->SetParameters(pk, ppk);
			return *conv;
		}
		break;
		case RSA2048:
		{
			Signer<2048>* conv = new Signer<2048>(rng);
			PublicKey<2048> pk;
			pk.n = n;
			pk.d = d;
			PrivateKey<2048> ppk;
			ppk.p = p;
			ppk.q = q;
			conv->SetParameters(pk, ppk);
			return *conv;
		}
		break;
		case RSA3072:
		{
			Signer<3072>* conv = new Signer<3072>(rng);
			PublicKey<3072> pk;
			pk.n = n;
			pk.d = d;
			PrivateKey<3072> ppk;
			ppk.p = p;
			ppk.q = q;
			conv->SetParameters(pk, ppk);
			return *conv;
		}
		break;
		case RSA4096:
		{
			Signer<4096>* conv = new Signer<4096>(rng);
			PublicKey<4096> pk;
			pk.n = n;
			pk.d = d;
			PrivateKey<4096> ppk;
			ppk.p = p;
			ppk.q = q;
			conv->SetParameters(pk, ppk);
			return *conv;
		}
		break;
		default:
			throw SecurityException(u8"سعة المفتاح غير معرفة");
		}
	}

	VerifierBase & ASymmetricKey::GetVerifierFromKey() const
	{
		switch (algorithm)
		{

		case RSA1024:
		{
			Verifier<1024>* conv = new Verifier<1024>();
			PublicKey<1024> pk;
			pk.n = n;
			pk.d = d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA2048:
		{
			Verifier<2048>* conv = new Verifier<2048>();
			PublicKey<2048> pk;
			pk.n = n;
			pk.d = d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA3072:
		{
			Verifier<3072>* conv = new Verifier<3072>();
			PublicKey<3072> pk;
			pk.n = n;
			pk.d = d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA4096:
		{
			Verifier<4096>* conv = new Verifier<4096>();
			PublicKey<4096> pk;
			pk.n = n;
			pk.d = d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		default:
			throw SecurityException(u8"سعة المفتاح غير معرفة");
		}
	}

	ASymmetricKey ASymmetricKey::Deserialize(InputStream & in)
	{
		ASymmetricKey key;
		in >> key;
		return key;
	}

	int ASymmetricKey::getKeyLength()
	{
		uint64_t a = (uint64_t)algorithm / 8;
		return a;
	}

	InputStream& operator >> (InputStream& in, ASymmetricKey& key)
	{
		uint32_t algorithm;
		in >> algorithm;
		key.algorithm = (PublicKeyAlgorithm)algorithm;
		in >> key.Title;
		in >> key.Description;
		in >> key.n;
		in >> key.d;
		in >> key.p;
		in >> key.q;
		return in;
	}
	OutputStream& operator << (OutputStream& out, const ASymmetricKey& key)
	{
		uint32_t algorithm = (PublicKeyAlgorithm)key.algorithm;
		out << algorithm;
		out << key.Title;
		out << key.Description;
		out << key.n;
		out << key.d;
		out << key.p;
		out << key.q;
		return out;
	}
}