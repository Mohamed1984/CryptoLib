#include "stdafx.h"
#include "TestAESFilter.h"
#include <AESInputFilter.h>
#include <AESOutputFilter.h>
#include <FileInputStream.h>
#include <FileOutputStream.h>
#include <SimplePRNG.h>
#include <AES_256.h>
#include <AESCipherConverter.h>
#include <AESDecipherConverter.h>

#define BUFFER_SIZE  256

using namespace Amaan;

TestAESFilter::TestAESFilter()
{
}


TestAESFilter::~TestAESFilter()
{
}

bool TestAESFilter::Test()
{
	SimplePRNG r;

	wchar_t fileName[] = L"J:\\t1.txt";

	uint8_t key[256 / 8];
	r.GenerateRandomBytes(key, 256 / 8);

	uint8_t iv[128 / 8];
	r.GenerateRandomBytes(iv, 128 / 8);

	AES_256 aes;
	aes.SetKey(key);

	BlockCipher cipher(aes);
	cipher.SetIV(iv);

	uint8_t buffer[BUFFER_SIZE];

	{
		FileInputStream o(fileName);

		FileOutputStream e(L"J:\\t1_enc.txt");

		AESOutputFilter out(e, cipher,r);

		int readBytes = 0;
		

		do {
			//generate random number to read
			int rn = r.GenerateInt32() % BUFFER_SIZE+1;

			readBytes=o.Read(buffer, rn);

			out.Write(buffer, readBytes);

		} while (readBytes != 0);
	}

	{
		FileInputStream e(L"J:\\t1_enc.txt");

		FileOutputStream d(L"J:\\t1_dec.txt");

		AESInputFilter in(e, cipher);

		int readBytes = 0;
		do {
			//generate random number to read
			int rn = r.GenerateInt32() % BUFFER_SIZE + 1;

			readBytes = in.Read(buffer, rn);

			d.Write(buffer, readBytes);

		} while (readBytes != 0);

		//d << in;
	}

	//test converters
	{
		FileInputStream o(fileName);

		FileOutputStream e(L"J:\\t1_enc1.txt");

		AESCipherConverter c(cipher,r);
		c(o, e);
		
	}

	{
		FileInputStream e(L"J:\\t1_enc1.txt");

		FileOutputStream d(L"J:\\t1_dec1.txt");

		AESDecipherConverter c(cipher);


		c(e, d);
		
	}

	return true;
}
