#include "stdafx.h"
#include "TestX509.h"
#include <LongInteger.h>
#include <Storage\Certificate.h>
#include <FileOutputStream.h>
#include <FileInputStream.h>

#include <SimplePRNG.h>

#include <Storage\SecureStore.h>

#define BIT_SIZE	2048

using namespace Amaan;

typedef Amaan::LongInteger<BIT_SIZE> LInt;
//typedef ModInteger<BIT_SIZE> MInt;


TestX509::TestX509()
{
}


TestX509::~TestX509()
{
}

bool TestX509::Test()
{
	SimplePRNG rng;


	//asymmetric key parameters
	/*uint32_t algorithm = 2048;

	{
		auto key = ASymmetricKey::GenerateNew(u8"Test Asym Key",
			u8"Test Asym Key Detaiu8", rng, (Amaan::PublicKeyAlgorithm)algorithm);


		FileOutputStream file(u8"I://certificates//testKey1.pk");
		file << key;
	}

	return true;*/

	
	FileInputStream file1(L"I:\\certificates\\testKey1.pk");

	auto key = ASymmetricKey::Deserialize(file1);

	/*{
		Certificate cert = Amaan::Certificate::GenerateNew(
			u8"OwnerTitle",
			u8"OwnerTitle",
			u8"Purpose",
			0,
			100000,
			key,
			1,
			rng);
		FileOutputStream file(u8"I://certificates//testCert1.amn");
		file << cert;

		return false;
	}*/


	FileInputStream file2(L"I:\\certificates\\certTB.cer");
	auto cert = Certificate::Deserialize(file2);
	


	{
		Amaan::FileOutputStream file(L"I:\\certificates\\cert.der");

		SecureStore store;
		store.AddASymmetricKey(key);
		store.AddCertificate(cert);

		store.SerializeStandardCertificate(cert,file,rng);

		file.Close();
	}
	{
		Amaan::FileInputStream in(L"I:\\certificates\\cert.der");
		Amaan::FileOutputStream out(L"I:\\certificates\\cert.txt");

		int conv[] = { '0','1','2','3','4','5','6',
		'7','8','9','a','b','c','d','e','f' };
		while (!in.EOS())
		{
			uint8_t data;
			in.Read(&data, 1);

			uint8_t low, high;
			low = data & 0xf;
			high = data >> 4;

			low = conv[low];
			high = conv[high];
			out.Write(&high, 1);
			out.Write(&low, 1);
		}
	}
	string a;

	return true;
}
