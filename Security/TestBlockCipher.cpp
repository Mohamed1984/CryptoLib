#include "stdafx.h"
#include "TestBlockCipher.h"
#include <BlockCipher.h>
#include <AES_256.h>

#define DATA_LEN 64


using namespace Amaan;


TestBlockCipher::TestBlockCipher()
{
}


TestBlockCipher::~TestBlockCipher()
{
}

bool TestBlockCipher::Test()
{
	AES_256 aes;
	BlockCipher c(aes);

	uint8_t key[32] = "abcdefghijklmnopq";

	uint8_t data[DATA_LEN];
	uint8_t enc_data[DATA_LEN+16];
	uint8_t dec_data[DATA_LEN+16];
	for (int i = 0; i < DATA_LEN; i++)
	{
		data[i] = i;
	}
	c.Begin();
	c.Encipher(data, enc_data, DATA_LEN / 2);
	c.EndEncipher(data + DATA_LEN / 2, enc_data + DATA_LEN / 2, DATA_LEN / 2);

	c.Begin();
	c.Decipher(enc_data, dec_data, DATA_LEN / 2);
	c.EndDecipher(enc_data + DATA_LEN / 2, dec_data + DATA_LEN / 2, DATA_LEN / 2 + 16);


	return false;
}
