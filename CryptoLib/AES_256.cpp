#include "AES_256.h"
namespace Amaan
{

	AES_256::AES_256()
	{
	}

	AES_256::~AES_256()
	{
		for (int i = 0; i < 8; i++)
		{
			Key[i] = 0;
		}
		for (int i = 0; i < nr + 1; i++)
		{
			for (int j = 0; j < 4; j++)
			{
				Kis[i][4 * j] = 0;
				Kis[i][4 * j + 1] = 0;
				Kis[i][4 * j + 2] = 0;
				Kis[i][4 * j + 3] = 0;
			}
		}
	}



	void AES_256::SetKey(const uint8_t K256[])
	{
		for (int i = 0; i < 8; i++)
		{
			Key[i] = K256[i * 4 + 0];
			Key[i] |= K256[i * 4 + 1] << 8;
			Key[i] |= K256[i * 4 + 2] << 16;
			Key[i] |= K256[i * 4 + 3] << 24;
		}
		formSubKeys();
	}



	inline void AES_256::formSubKeys()
	{
		uint32_t W[4 * (nr + 1)];

		for (int i = 0; i < 256 / 32; i++)
		{
			W[i] = Key[i];
		}

		int off = 0;

		uint8_t RC = 1;
		do
		{
			W[off + 8] = W[off] ^ g(W[off + 7], RC);
			W[off + 9] = W[off + 8] ^ W[off + 1];
			W[off + 10] = W[off + 9] ^ W[off + 2];
			W[off + 11] = W[off + 10] ^ W[off + 3];
			W[off + 12] = h(W[off + 11]) ^ W[off + 4];
			W[off + 13] = W[off + 12] ^ W[off + 5];
			W[off + 14] = W[off + 13] ^ W[off + 6];
			W[off + 15] = W[off + 14] ^ W[off + 7];

			RC = mulBy2(RC);
			off += 8;
		} while (off < 48);
		W[off + 8] = W[off] ^ g(W[off + 7], RC);
		W[off + 9] = W[off + 8] ^ W[off + 1];
		W[off + 10] = W[off + 9] ^ W[off + 2];
		W[off + 11] = W[off + 10] ^ W[off + 3];

		for (int i = 0; i < nr + 1; i++)
		{
			for (int j = 0; j < 4; j++)
			{
				Kis[i][4 * j] = W[i * 4 + j] & 0xff;
				Kis[i][4 * j + 1] = (W[i * 4 + j] >> 8) & 0xff;
				Kis[i][4 * j + 2] = (W[i * 4 + j] >> 16) & 0xff;
				Kis[i][4 * j + 3] = (W[i * 4 + j] >> 24) & 0xff;
			}
		}
	}

	int AES_256::numberOfRounds()
	{
		return nr;
	}

	uint8_t * AES_256::K(int index)
	{
		return Kis[index];
	}

}