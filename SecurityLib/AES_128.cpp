#include "AES_128.h"


namespace Amaan
{

	AES_128::AES_128()
	{

	}



	AES_128::~AES_128()
	{
		for (int i = 0; i < 4; i++)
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

	void AES_128::SetKey(const uint8_t K128[])
	{
		for (int i = 0; i < 4; i++)
		{
			Key[i] = K128[i * 4 + 0];
			Key[i] |= K128[i * 4 + 1] << 8;
			Key[i] |= K128[i * 4 + 2] << 16;
			Key[i] |= K128[i * 4 + 3] << 24;
		}
		formSubKeys();
	}

	int AES_128::numberOfRounds()
	{
		return nr;
	}

	uint8_t * AES_128::K(int index)
	{
		return Kis[index];
	}

	inline void AES_128::formSubKeys()
	{
		uint32_t W[4 * (nr + 1)];

		for (int i = 0; i < 128 / 32; i++)
		{
			W[i] = Key[i];
		}

		int off = 0;

		uint8_t RC = 1;
		do
		{
			W[off + 4] = W[off] ^ g(W[off + 3], RC);
			W[off + 5] = W[off + 4] ^ W[off + 1];
			W[off + 6] = W[off + 5] ^ W[off + 2];
			W[off + 7] = W[off + 6] ^ W[off + 3];

			RC = mulBy2(RC);
			off += 4;
		} while (off < 40);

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
}