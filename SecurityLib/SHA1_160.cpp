#define _CRTDBG_MAP_ALLOC  
#include <stdlib.h>  
#include <crtdbg.h>  

#include "SHA1_160.h"
#include <cassert>
#include "LongInteger.h"


namespace Amaan {
	SHA1_160::SHA1_160()
	{
		segmentSize = 0;

		A = 0x67452301;
		B = 0xEFCDAB89;
		C = 0x98BADCFE;
		D = 0x10325476;
		E = 0xC3D2E1F0;

		AR = 0x67452301;
		BR = 0xEFCDAB89;
		CR = 0x98BADCFE;
		DR = 0x10325476;
		ER = 0xC3D2E1F0;
	}


	SHA1_160::~SHA1_160()
	{
		A = 0; B = 0; C = 0; D = 0; E = 0;
		AR = 0; BR = 0; CR = 0; DR = 0; ER = 0;
		for (int i = 0; i < BlockLength; i++)
			Block[i] = 0;
	}

	void SHA1_160::WriteData(uint8_t * data, int length)
	{
		int dataFillOffset = 0;
		do
		{
			//fill the buffer
			if (segmentSize + length - dataFillOffset < BlockLength)
			{
				for (int i = 0; i < length - dataFillOffset; i++)
				{
					assert(segmentSize + i < BlockLength);
					assert(dataFillOffset + i < length);
					Block[segmentSize + i] = data[dataFillOffset + i];
				}
				segmentSize += (length - dataFillOffset);
				dataFillOffset = length;
			}
			else
			{
				//fill the buffer to R
				for (int i = 0; i < BlockLength - segmentSize; i++)
				{
					assert(segmentSize + i < BlockLength);
					assert(dataFillOffset + i < length);
					Block[segmentSize + i] = data[dataFillOffset + i];
				}
				processSegment();
				augmentSegment();


				//clear buffer and fill in the remaining of the data
				dataFillOffset += (BlockLength - segmentSize);
				segmentSize = 0;
			}
		} while (dataFillOffset < length);
	}

	void SHA1_160::EndData()
	{
		//add padding
		assert(segmentSize < BlockLength);

		if (segmentSize == 0)
			return;

		for (int i = segmentSize; i < BlockLength; i++)
		{
			Block[i] = 0x0;
		}
		Block[segmentSize] = 0x1;

		//if there is a room to store length
		if (BlockLength - segmentSize > 8)
		{
			Block[BlockLength - 1] = segmentSize >> 8;
			Block[BlockLength - 2] = segmentSize & 0xff;
		}

		processSegment();

		augmentSegment();

		//add extra block to add length field
		if (BlockLength - segmentSize < 8)
		{
			for (int i = 0; i < BlockLength; i++)
				Block[i] = 0;
			Block[BlockLength - 1] = segmentSize >> 8;
			Block[BlockLength - 2] = segmentSize & 0xff;
			processSegment();
			augmentSegment();
		}
		segmentSize = 0;
	}

	void SHA1_160::GetHashResult(uint8_t * result)
	{
		result[0] = AR & 0xff;
		result[1] = (AR >> 8) & 0xff;
		result[2] = (AR >> 16) & 0xff;
		result[3] = (AR >> 24) & 0xff;

		result[4] = BR & 0xff;
		result[5] = (BR >> 8) & 0xff;
		result[6] = (BR >> 16) & 0xff;
		result[7] = (BR >> 24) & 0xff;

		result[8] = CR & 0xff;
		result[9] = (CR >> 8) & 0xff;
		result[10] = (CR >> 16) & 0xff;
		result[11] = (CR >> 24) & 0xff;

		result[12] = DR & 0xff;
		result[13] = (DR >> 8) & 0xff;
		result[14] = (DR >> 16) & 0xff;
		result[15] = (DR >> 24) & 0xff;

		result[16] = ER & 0xff;
		result[17] = (ER >> 8) & 0xff;
		result[18] = (ER >> 16) & 0xff;
		result[19] = (ER >> 24) & 0xff;
	}

	int SHA1_160::GetHashResultCount()
	{
		return L;
	}

	void SHA1_160::augmentSegment()
	{
		uint64_t a, b, c, d, e, carry;
		a = AR; b = BR; c = CR; d = DR; e = ER;

		a = a + A;
		carry = a >> 32;
		b = b + B + carry;
		carry = b >> 32;
		c = c + C + carry;
		carry = c >> 32;
		d = d + D + carry;
		carry = d >> 32;
		e = e + E + carry;

		AR = a & 0xffffffff;
		BR = b & 0xffffffff;
		CR = c & 0xffffffff;
		DR = d & 0xffffffff;
		ER = e & 0xffffffff;
	}

	void SHA1_160::processSegment()
	{
		int rindex = 0;
		uint32_t Ws[80];

		for (int i = 0; i < 16; i++)
		{
			Ws[i] = Block[i * 4 + 0];
			Ws[i] += (Block[i * 4 + 1] << 8);
			Ws[i] += (Block[i * 4 + 2] << 16);
			Ws[i] += (Block[i * 4 + 3] << 24);
		}
		for (int i = 16; i < 80; i++)
		{
			Ws[i] = Ws[i - 16] ^ Ws[i - 14] ^ Ws[i - 8] ^ Ws[i - 3];
			leftRotate(Ws[i], 1);
		}

		//first step
		uint32_t temp;
		for (int i = 0; i < 20; i++)
		{
			temp = f1(B, C, D);
			temp = temp + E;
			E = D;
			D = C;
			leftRotate(B, 30);
			C = B;
			B = A;
			leftRotate(A, 5);
			A = A + temp + Ws[i] + 0x5A827999;
		}

		//second step
		for (int i = 0; i < 20; i++)
		{
			temp = f2(B, C, D);
			temp = temp + E;
			E = D;
			D = C;
			leftRotate(B, 30);
			C = B;
			B = A;
			leftRotate(A, 5);
			A = A + temp + Ws[i] + 0x6ED9EBA1;
		}
		//third step
		for (int i = 0; i < 20; i++)
		{
			temp = f3(B, C, D);
			temp = temp + E;
			E = D;
			D = C;
			leftRotate(B, 30);
			C = B;
			B = A;
			leftRotate(A, 5);
			A = A + temp + Ws[i] + 0x8F1BBCDC;
		}
		//fourth step
		for (int i = 0; i < 20; i++)
		{
			temp = f4(B, C, D);
			temp = temp + E;
			E = D;
			D = C;
			leftRotate(B, 30);
			C = B;
			B = A;
			leftRotate(A, 5);
			A = A + temp + Ws[i] + 0xCA62C1D6;
		}
	}


	inline void SHA1_160::leftRotate(uint32_t & value, int shift)
	{
		shift = shift % 32;
		uint32_t truncated = value;
		value <<= shift;
		truncated >>= (32 - shift);
		value = value | truncated;
	}

	inline void SHA1_160::rightRotate(uint32_t & value, int shift)
	{
		shift = shift % 32;
		uint64_t truncated = value;
		value >>= shift;
		truncated <<= (32 - shift);
		value = value | truncated;
	}

	inline uint32_t SHA1_160::f1(uint32_t B, uint32_t C, uint32_t D)
	{
		return (B&C) | (~B & D);
	}

	inline uint32_t SHA1_160::f2(uint32_t B, uint32_t C, uint32_t D)
	{
		return B^C^D;
	}

	inline uint32_t SHA1_160::f3(uint32_t B, uint32_t C, uint32_t D)
	{
		return (B&C) | (B & D) | (C&D);
	}

	inline uint32_t SHA1_160::f4(uint32_t B, uint32_t C, uint32_t D)
	{
		return B^C^D;
	}

	void SHA1_160::Reset()
	{
		segmentSize = 0;

		A = 0x67452301;
		B = 0xEFCDAB89;
		C = 0x98BADCFE;
		D = 0x10325476;
		E = 0xC3D2E1F0;

		AR = 0x67452301;
		BR = 0xEFCDAB89;
		CR = 0x98BADCFE;
		DR = 0x10325476;
		ER = 0xC3D2E1F0;
	}
}