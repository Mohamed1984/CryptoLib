#include "stdafx.h"
#include "TestAES.h"

#include <AES_256.h>
#include <AES_128.h>
#include <LongInteger.h>


using namespace Amaan;

TestAES::TestAES()
{
}


TestAES::~TestAES()
{
}

bool TestAES::Test()
{
	//Test Data
	//Key 08090A0B0D0E0F10121314151718191A1C1D1E1F21222324262728292B2C2D2E
	//	Plaintext : 069A007FC76A459F98BAF917FEDF9521
	//	Ciphertext : 080e9517eb1677719acf728086040ae3

	AES_256 aes256;

	LongInteger<256> key256Int;
	LongInteger<128> dataInt, resultInt;
	//keyInt = LongInteger<256>::FromHexString("7f498a034f6113a73abd442bade3fb10");
	//dataInt = LongInteger<128>::FromHexString("5241ead9a89ca31a7147f53a5bf6d96a");
	//resultInt = LongInteger<128>::FromHexString("22f09171bc67d0661d1c25f181a69f33");


	//keyInt = LongInteger<256>::FromHexString("0");
	//dataInt = LongInteger<128>::FromHexString("014730f80ac625fe84f026c60bfd547d");
	//resultInt = LongInteger<128>::FromHexString("5c9d844ed46f9885085e5d6a4f94c7d7");


	key256Int = LongInteger<256>::FromHexString("08090A0B0D0E0F10121314151718191A1C1D1E1F21222324262728292B2C2D2E");
	dataInt = LongInteger<128>::FromHexString("069A007FC76A459F98BAF917FEDF9521");
	resultInt = LongInteger<128>::FromHexString("080e9517eb1677719acf728086040ae3");

	//keyInt = LongInteger<256>::FromHexString("0000000000000000000000000000000000000000000000000000000000000001");
	//dataInt = LongInteger<128>::FromHexString("0");
	//resultInt = LongInteger<128>::FromHexString("66e94bd4ef8a2c3b884cfa59ca342b2e");

	//keyInt = LongInteger<256>::FromHexString("0");
	//dataInt = LongInteger<128>::FromHexString("0");
	//resultInt = LongInteger<128>::FromHexString("5c9d844ed46f9885085e5d6a4f94c7d7");
	//dataInt = LongInteger<128>::FromHexString("54776F204F6E65204E696E652054776F");

	uint8_t key256[32];
	key256Int.ToByteArray(key256,false);
	uint8_t data[16];
	dataInt.ToByteArray(data,false);
	uint8_t result[16];
	resultInt.ToByteArray(result,false);

	aes256.SetKey(key256);
	aes256.Process(data);

	//Test AES 128
	AES_128 aes128;

	LongInteger<128> key128Int;
	uint8_t key128[16];

	key128Int= LongInteger<128>::FromHexString("5468617473206D79204B756E67204675");
	dataInt= LongInteger<128>::FromHexString("54776F204F6E65204E696E652054776F");
	resultInt= LongInteger<128>::FromHexString("29C3505F571420F6402299B31A02D73A");
	key128Int.ToByteArray(key128, false);
	dataInt.ToByteArray(data,false);

	aes128.SetKey(key128);
	aes128.Process(data);

	return false;
}
