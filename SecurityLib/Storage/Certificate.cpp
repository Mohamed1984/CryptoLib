#include "Certificate.h"
#include "../DynamicMemoryStream.h"
#include "../Signer.h"
#include "../Verifier.h"
#include "../SHA3_512.h"
#include "../RSAEncryptionConverter.h"
#include "../RSADecryptionConverter.h"
#include "../basic.h"
#include <cassert>

//#include "../X509Certificate/x509.h"


/*#define TAG_SEQ	0x30
#define TAG_INT 0x02
#define TAG_BIT_STRING 0x03
#define TAG_SET 0x31
#define TAG_BOOLEAN 0x01
#define TAG_NULL 0x05
#define TAG_OBJECT 0x06
#define TAG_CHOICE 0x16			//GET CORRECT VALUE
#define TAG_OPTIONAL_0	0xa0
*/
namespace Amaan {

	Certificate Certificate::Empty;


	Certificate::Certificate()
	{
		Version = V1;
		SerialNumber = 0;
		SigningAlgorithm = SHA3_512_RSA_2048;
	}


	Certificate::~Certificate()
	{
		for (auto& e : Signature)
		{
			e = 0;
		}
	}

	Certificate Certificate::GenerateNew(std::string OwnerTitle, std::string OwnerDetails, std::string Purpose, uint64_t FromTime, uint64_t ToTime, ASymmetricKey ownerKey,LongInteger<128> SerialNumber, RNG & rng)
	{
		Certificate cert;
		cert.Version = V1;
		//set certificate serial number
		cert.SerialNumber = SerialNumber;

		cert.OwnerTitle = OwnerTitle;
		cert.OwnerDetails = OwnerDetails;
		cert.Purpose = Purpose;
		cert.FromTime = FromTime;
		cert.ToTime = ToTime;

		//set certificate owner public key
		cert.OwnerPublicKey.Algorithm = ownerKey.getPublicKeyAlgorithm();
		cert.OwnerPublicKey.n = ownerKey.getN();
		cert.OwnerPublicKey.d = ownerKey.getD();

		//now add Issuer info and generate the signature
		cert.SignMe(ownerKey, rng);

		return cert;
	}

	bool Certificate::operator<(const Certificate & other) const
	{
		return this->Signature < other.Signature;
	}

	void Certificate::SignMe(ASymmetricKey& signerKey, RNG& rng)
	{
		IssuerPublicKey = GetKeyInfoFromKey(signerKey);
		SigningAlgorithm = GetSignAlgorithmFromKey(signerKey);

		uint16_t signAlgorithm = (uint16_t)SigningAlgorithm;



		DynamicMemoryStream m;
		uint8_t version = (uint8_t)Version;
		m << version;
		m << SerialNumber;
		m << OwnerTitle;
		m << OwnerDetails;
		m << Purpose;
		m << OwnerPublicKey;
		m << FromTime;
		m << ToTime;
		m << IssuerPublicKey;


		m << signAlgorithm;
		m.Seek(0);

		DynamicMemoryStream signStream;

		switch (SigningAlgorithm)
		{
		case SHA3_512_RSA_1024:
		{
			Amaan::Signer<1024> signer(rng);
			PublicKey<1024> publicKey;
			publicKey.n = signerKey.getN();
			publicKey.d = signerKey.getD();
			PrivateKey<1024> privateKey;
			privateKey.p = signerKey.getP();
			privateKey.q = signerKey.getQ();
			signer.SetParameters(publicKey, privateKey);
			signer(m, signStream);
			Signature.resize(1024 / 8);
		}
		break;
		case SHA3_512_RSA_2048:
		{
			Amaan::Signer<2048> signer(rng);
			PublicKey<2048> publicKey;
			publicKey.n = signerKey.getN();
			publicKey.d = signerKey.getD();
			PrivateKey<2048> privateKey;
			privateKey.p = signerKey.getP();
			privateKey.q = signerKey.getQ();
			signer.SetParameters(publicKey, privateKey);
			signer(m, signStream);
			Signature.resize(2048 / 8);
		}
		break;
		case SHA3_512_RSA_3072:
		{
			Amaan::Signer<3072> signer(rng);
			PublicKey<3072> publicKey;
			publicKey.n = signerKey.getN();
			publicKey.d = signerKey.getD();
			PrivateKey<3072> privateKey;
			privateKey.p = signerKey.getP();
			privateKey.q = signerKey.getQ();
			signer.SetParameters(publicKey, privateKey);
			signer(m, signStream);
			Signature.resize(3072 / 8);
		}
		break;
		case SHA3_512_RSA_4096:
		{
			Amaan::Signer<4096> signer(rng);
			PublicKey<4096> publicKey;
			publicKey.n = signerKey.getN();
			publicKey.d = signerKey.getD();
			PrivateKey<4096> privateKey;
			privateKey.p = signerKey.getP();
			privateKey.q = signerKey.getQ();
			signer.SetParameters(publicKey, privateKey);
			signer(m, signStream);
			Signature.resize(4096 / 8);
		}
		break;
		}
		signStream.Seek(0);
		for (auto& e : Signature)
		{
			signStream >> e;
		}
	}

	bool Certificate::VerifyMe() const
	{
		DynamicMemoryStream m;
		uint8_t version = (uint8_t)Version;
		m << version;
		m << SerialNumber;
		m << OwnerTitle;
		m << OwnerDetails;
		m << Purpose;
		m << OwnerPublicKey;
		m << FromTime;
		m << ToTime;
		m << IssuerPublicKey;

		uint16_t signAlgorithm = (uint16_t)SigningAlgorithm;
		m << signAlgorithm;

		m.Seek(0);


		DynamicMemoryStream signStream;
		for (auto& e : Signature)
		{
			signStream << e;
		}

		signStream.Seek(0);

		switch (SigningAlgorithm)
		{
			/*case SHA3_512_RSA_512:
			{
				Verifier<512> ver;
				PublicKey<512> publicKey;
				publicKey.n = IssuerPublicKey.n;
				publicKey.d = IssuerPublicKey.d;
				ver.SetParameters(publicKey);
				return ver.Verify(m, signStream);
			}*/
			break;
		case SHA3_512_RSA_1024:
		{
			Verifier<1024> ver;
			PublicKey<1024> publicKey;
			publicKey.n = IssuerPublicKey.n;
			publicKey.d = IssuerPublicKey.d;
			ver.SetParameters(publicKey);
			return ver.Verify(m, signStream);
		}
		break;
		case SHA3_512_RSA_2048:
		{
			Verifier<2048> ver;
			PublicKey<2048> publicKey;
			publicKey.n = IssuerPublicKey.n;
			publicKey.d = IssuerPublicKey.d;
			ver.SetParameters(publicKey);
			return ver.Verify(m, signStream);
		}
		break;
		case SHA3_512_RSA_3072:
		{
			Verifier<3072> ver;
			PublicKey<3072> publicKey;
			publicKey.n = IssuerPublicKey.n;
			publicKey.d = IssuerPublicKey.d;
			ver.SetParameters(publicKey);
			return ver.Verify(m, signStream);
		}
		break;
		case SHA3_512_RSA_4096:
		{
			Verifier<4096> ver;
			PublicKey<4096> publicKey;
			publicKey.n = IssuerPublicKey.n;
			publicKey.d = IssuerPublicKey.d;
			ver.SetParameters(publicKey);
			return ver.Verify(m, signStream);
		}
		break;
		}
		return false;
	}

	PublicKeyInfo Certificate::GetKeyInfoFromKey(ASymmetricKey & key)
	{
		PublicKeyInfo keyInfo;
		keyInfo.Algorithm = key.getPublicKeyAlgorithm();

		keyInfo.n = key.getN();
		keyInfo.d = key.getD();
		return keyInfo;
	}

	SIGN_ALGORITHM Certificate::GetSignAlgorithmFromKey(ASymmetricKey & key)
	{
		switch (key.getPublicKeyAlgorithm())
		{
		case RSA1024:
			return SHA3_512_RSA_1024;
			break;
		case RSA2048:
			return SHA3_512_RSA_2048;
			break;
		case RSA3072:
			return SHA3_512_RSA_3072;
			break;
		case RSA4096:
			return SHA3_512_RSA_4096;
			break;
		default:
			throw FormatException(u8"حجم المفتاح المطلوب غير متاح");
		}
	}

	StreamConverter & Certificate::GetEncryptorFromCertificate(RNG& rng) const
	{
		switch (OwnerPublicKey.Algorithm)
		{
		case RSA512:
		{
			RSAEncryptionConverter<512>* conv = new RSAEncryptionConverter<512>(rng);
			PublicKey<512> pk;
			pk.n = OwnerPublicKey.n;
			pk.d = OwnerPublicKey.d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA1024:
		{
			RSAEncryptionConverter<1024>* conv = new RSAEncryptionConverter<1024>(rng);
			PublicKey<1024> pk;
			pk.n = OwnerPublicKey.n;
			pk.d = OwnerPublicKey.d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA2048:
		{
			RSAEncryptionConverter<2048>* conv = new RSAEncryptionConverter<2048>(rng);
			PublicKey<2048> pk;
			pk.n = OwnerPublicKey.n;
			pk.d = OwnerPublicKey.d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA3072:
		{
			RSAEncryptionConverter<3072>* conv = new RSAEncryptionConverter<3072>(rng);
			PublicKey<3072> pk;
			pk.n = OwnerPublicKey.n;
			pk.d = OwnerPublicKey.d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA4096:
		{
			RSAEncryptionConverter<4096>* conv = new RSAEncryptionConverter<4096>(rng);
			PublicKey<4096> pk;
			pk.n = OwnerPublicKey.n;
			pk.d = OwnerPublicKey.d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		default:
			throw SecurityException(u8"سعة المفتاح غير معرفة");
		}
	}

	VerifierBase & Certificate::GetVerifierFromCertificate() const
	{
		switch (OwnerPublicKey.Algorithm)
		{
		case RSA1024:
		{
			Verifier<1024>* conv = new Verifier<1024>();
			PublicKey<1024> pk;
			pk.n = OwnerPublicKey.n;
			pk.d = OwnerPublicKey.d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA2048:
		{
			Verifier<2048>* conv = new Verifier<2048>();
			PublicKey<2048> pk;
			pk.n = OwnerPublicKey.n;
			pk.d = OwnerPublicKey.d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA3072:
		{
			Verifier<3072>* conv = new Verifier<3072>();
			PublicKey<3072> pk;
			pk.n = OwnerPublicKey.n;
			pk.d = OwnerPublicKey.d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		case RSA4096:
		{
			Verifier<4096>* conv = new Verifier<4096>();
			PublicKey<4096> pk;
			pk.n = OwnerPublicKey.n;
			pk.d = OwnerPublicKey.d;
			conv->SetParameters(pk);
			return *conv;
		}
		break;
		default:
			throw SecurityException(u8"سعة المفتاح غير معرفة");
		}
	}

	bool Certificate::IsSelfSigned() const
	{
		return OwnerPublicKey.n == IssuerPublicKey.n;
	}




	InputStream& operator >> (InputStream& in, Certificate& cert)
	{
		uint8_t version;
		in >> version;
		cert.Version = (CERT_VERSION)version;

		in >> cert.SerialNumber;
		in >> cert.OwnerTitle;
		in >> cert.OwnerDetails;
		in >> cert.Purpose;
		in >> cert.OwnerPublicKey;
		in >> cert.FromTime;
		in >> cert.ToTime;
		in >> cert.IssuerPublicKey;

		uint16_t signAlgorithm;
		in >> signAlgorithm;
		cert.SigningAlgorithm = (SIGN_ALGORITHM)signAlgorithm;

		in >> cert.Signature;

		return in;
	}
	OutputStream& operator << (OutputStream& out, const Certificate& cert)
	{
		uint8_t version = (uint8_t)cert.Version;
		out << version;
		out << cert.SerialNumber;
		out << cert.OwnerTitle;
		out << cert.OwnerDetails;
		out << cert.Purpose;
		out << cert.OwnerPublicKey;
		out << cert.FromTime;
		out << cert.ToTime;
		out << cert.IssuerPublicKey;

		uint16_t signAlgorithm = (uint16_t)cert.SigningAlgorithm;
		out << signAlgorithm;
		out << cert.Signature;

		return out;
	}

	InputStream& operator >> (InputStream& in, PublicKeyInfo& key)
	{
		uint32_t algorithm;

		in >> algorithm;

		key.Algorithm = (PublicKeyAlgorithm)algorithm;

		in >> key.n;

		in >> key.d;

		return in;
	}
	OutputStream& operator << (OutputStream& out, const PublicKeyInfo& key)
	{
		uint32_t algorithm = (uint32_t)key.Algorithm;

		out << algorithm;

		out << key.n;

		out << key.d;

		return out;
	}

	CERT_VERSION Certificate::getVersion()
	{
		return Version;
	}

	LongInteger<Certificate::SerialNumberBitSize> Certificate::getSerialNumber() const
	{
		return SerialNumber;
	}

	std::string Certificate::getOwnerTitle() const
	{
		return OwnerTitle;
	}

	std::string Certificate::getOwnerDetails() const
	{
		return OwnerDetails;
	}

	std::string Certificate::getPurpose() const
	{
		return Purpose;
	}

	PublicKeyInfo Certificate::getOwnerPublicKey() const
	{
		return OwnerPublicKey;
	}

	uint64_t Certificate::getFromTime() const
	{
		return FromTime;
	}

	uint64_t Certificate::getToTime() const
	{
		return ToTime;
	}

	PublicKeyInfo Certificate::getIssuerPublicKey() const
	{
		return IssuerPublicKey;
	}

	SIGN_ALGORITHM Certificate::getSigningAlgorithm() const
	{
		return SigningAlgorithm;
	}

	CertificateSignature Certificate::getSignature() const
	{
		return Signature;
	}

	Certificate Certificate::Deserialize(InputStream & in)
	{
		Certificate c;
		in >> c;
		return c;
	}

}