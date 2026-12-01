#include "SHA3.h"
#include <cassert>

namespace Amaan {
	SHA3::SHA3(uint8_t * SegmentBuffer)
	{
		segment = SegmentBuffer;
		Reset();
	}

	SHA3::~SHA3()
	{
		for (int i = 0; i < B; i++)
			BStr[i] = 0;
		for (int i = 0; i < 5; i++)
			for (int j = 0; j < 5; j++)
				state[i][j] = 0;
	}

	void SHA3::WriteData(uint8_t * data, int length)
	{
		int dataFillOffset = 0;
		do
		{
			//fill the buffer
			if (bufferSize + length - dataFillOffset < R())
			{
				for (int i = 0; i < length - dataFillOffset; i++)
				{
					segment[bufferSize + i] = data[dataFillOffset + i];
				}
				bufferSize += length - dataFillOffset;
				dataFillOffset = length;
			}
			else
			{
				//fill the buffer to R
				for (int i = 0; i < R() - bufferSize; i++)
				{
					segment[bufferSize + i] = data[dataFillOffset + i];
				}
				augmentSlice();
				processSegment();
				//clear buffer and fill in the remaining of the data
				dataFillOffset += (R() - bufferSize);
				bufferSize = 0;
			}
		} while (dataFillOffset < length);
	}

	void SHA3::EndData()
	{
		//add padding
		assert(bufferSize < R());

		for (int i = bufferSize; i < R(); i++)
		{
			segment[i] = 0x0;
		}
		//add the 01 bits at end of message
		//then add 10*1 padding
		segment[bufferSize] = 0x06;
		segment[R() - 1] |= 0x80;
		augmentSlice();
		processSegment();

	}

	void SHA3::GetHashResult(uint8_t * result)
	{
		for (int i = 0; i < d(); i++)
			result[i] = BStr[i];
	}

	int SHA3::GetHashResultCount()
	{
		return d();
	}

	void SHA3::Reset()
	{
		bufferSize = 0;

		for (auto& byte : BStr)
			byte = 0;
	}

	const int SHA3::R()
	{
		return B - C();
	}



	void SHA3::augmentSlice()
	{
		for (int i = 0; i < R(); i++)
		{
			BStr[i] = BStr[i] ^ segment[i];
		}
	}


	void SHA3::processSegment()
	{
		ToStateArray(BStr);
		for (int ni = 0; ni < nr; ni++)
		{
			step1();
			step2();
			step3();
			step4();
			step5(ni);
		}
		FromStateArray(BStr);
	}

	void SHA3::ToStateArray(uint8_t * str)
	{
		int wbyte = w / 8;
		for (int x = 0; x < 5; x++)
		{
			for (int y = 0; y < 5; y++)
			{
				state[x][y] = 0;
				for (uint64_t z = 0; z < wbyte; z++)
				{
					state[x][y] |= ((uint64_t)str[wbyte * (5 * y + x) + z]) << (z * 8);
				}
			}
		}
	}

	void SHA3::FromStateArray(uint8_t * str)
	{
		int wbyte = w / 8;
		for (int x = 0; x < 5; x++)
		{
			for (int y = 0; y < 5; y++)
			{
				for (int z = 0; z < wbyte; z++)
				{
					str[wbyte * (5 * y + x) + z] = (state[x][y] >> (z * 8)) & 0xff;
				}
			}
		}
	}


	void SHA3::step1()
	{
		uint64_t C[5];
		for (int x = 0; x < 5; x++)
		{
			uint64_t a = 0;
			for (int y = 0; y < 5; y++)
			{
				a = a^state[x][y];
			}
			C[x] = a;
		}
		uint64_t D[5];
		for (int x = 0; x < 5; x++)
		{
			for (int z = 0; z < w; z++)
			{
				uint64_t C1 = 0;
				uint64_t C2 = 0;

				int xIndex = x - 1;
				if (xIndex < 0)
					xIndex += 5;

				C1 = C[xIndex];

				xIndex = x + 1;
				if (xIndex >= 5)
					xIndex -= 5;

				C2 = C[xIndex];
				leftRotate(C2, 1);

				D[x] = C1^C2;
			}
		}

		for (int x = 0; x < 5; x++)
		{
			for (int y = 0; y < 5; y++)
			{
				state[x][y] =
					state[x][y] ^ D[x];
			}
		}
	}

	void SHA3::step2()
	{
		int x = 1;
		int y = 0;
		for (int t = 0; t < 24; t++)
		{
			int xIndex = x;
			int yIndex = y;

			int rotate = ((t + 1)*(t + 2)) / 2;

			leftRotate(state[xIndex][yIndex], rotate);

			x = yIndex;
			y = 2 * xIndex + 3 * yIndex;
			y = y % 5;
		}
	}

	void SHA3::step3()
	{
		uint64_t temp[5][5];
		for (int x = 0; x < 5; x++)
		{
			for (int y = 0; y < 5; y++)
			{
				int xsrc = (x + 3 * y) % 5;
				int ysrc = x;
				temp[x][y] = state[xsrc][ysrc];
			}
		}
		for (int x = 0; x < 5; x++)
		{
			for (int y = 0; y < 5; y++)
			{
				state[x][y] = temp[x][y];
			}
		}
	}

	void SHA3::step4()
	{
		uint64_t temp[5][5];
		uint64_t mask = -1;//0xffffff...
		for (int x = 0; x < 5; x++)
		{
			for (int y = 0; y < 5; y++)
			{
				temp[x][y] = state[x][y] ^ (
					(state[(x + 1) % 5][y] ^ mask)&
					state[(x + 2) % 5][y]
					);
			}
		}
		for (int x = 0; x < 5; x++)
		{
			for (int y = 0; y < 5; y++)
			{
				state[x][y] = temp[x][y];
			}
		}
	}

	void SHA3::step5(int ni)
	{
		uint64_t& s = state[0][0];
		uint64_t RC = 0;

		int l = 6;
		for (int j = 0; j <= l; j++)
		{
			if (rc(j + 7 * ni))
			{
				RC |= (0x1i64 << ((0x1 << j) - 1));
			}
		}
		s ^= RC;
	}

	bool SHA3::rc(int t)
	{
		t = t % 255;
		if (t == 0)
			return 1;

		uint32_t R = 0x1;
		for (int i = 0; i < t; i++)
		{
			R <<= 1;
			if ((R & 0x100) != 0)
			{
				R ^= 0x71;
			}
			R &= 0xff;
		}
		if ((R & 0x1) != 0)
			return true;
		return false;
	}

	inline void SHA3::leftRotate(uint64_t & value, int shift)
	{
		shift = shift % 64;
		uint64_t truncated = value;
		value <<= shift;
		truncated >>= (64 - shift);
		value = value | truncated;
	}

	inline void SHA3::rightRotate(uint64_t & value, int shift)
	{
		shift = shift % 64;
		uint64_t truncated = value;
		value >>= shift;
		truncated <<= (64 - shift);
		value = value | truncated;
	}

}