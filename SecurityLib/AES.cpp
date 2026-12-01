#include "AES.h"


namespace Amaan {
	AES::AES()
	{
	} 


	AES::~AES()
	{
	}

	//processes 128-bit of data
	void AES::Process(uint8_t data[])
	{
		int nr = numberOfRounds();

		data[0] = data[0] ^ K(0)[0];
		data[1] = data[1] ^ K(0)[1];
		data[2] = data[2] ^ K(0)[2];
		data[3] = data[3] ^ K(0)[3];
		data[4] = data[4] ^ K(0)[4];
		data[5] = data[5] ^ K(0)[5];
		data[6] = data[6] ^ K(0)[6];
		data[7] = data[7] ^ K(0)[7];
		data[8] = data[8] ^ K(0)[8];
		data[9] = data[9] ^ K(0)[9];
		data[10] = data[10] ^ K(0)[10];
		data[11] = data[11] ^ K(0)[11];
		data[12] = data[12] ^ K(0)[12];
		data[13] = data[13] ^ K(0)[13];
		data[14] = data[14] ^ K(0)[14];
		data[15] = data[15] ^ K(0)[15];

		//14 round
		for (int i = 1; i <= nr - 1; i++)
		{
			round(data, K(i));
		}

		//last round
		//byte substitute
		data[0] = sbox[data[0]];
		data[1] = sbox[data[1]];
		data[2] = sbox[data[2]];
		data[3] = sbox[data[3]];
		data[4] = sbox[data[4]];
		data[5] = sbox[data[5]];
		data[6] = sbox[data[6]];
		data[7] = sbox[data[7]];
		data[8] = sbox[data[8]];
		data[9] = sbox[data[9]];
		data[10] = sbox[data[10]];
		data[11] = sbox[data[11]];
		data[12] = sbox[data[12]];
		data[13] = sbox[data[13]];
		data[14] = sbox[data[14]];
		data[15] = sbox[data[15]];

		//Diffusion
		shiftRows(data);

		//add Ki
		data[0] = data[0] ^ K(nr)[0];
		data[1] = data[1] ^ K(nr)[1];
		data[2] = data[2] ^ K(nr)[2];
		data[3] = data[3] ^ K(nr)[3];
		data[4] = data[4] ^ K(nr)[4];
		data[5] = data[5] ^ K(nr)[5];
		data[6] = data[6] ^ K(nr)[6];
		data[7] = data[7] ^ K(nr)[7];
		data[8] = data[8] ^ K(nr)[8];
		data[9] = data[9] ^ K(nr)[9];
		data[10] = data[10] ^ K(nr)[10];
		data[11] = data[11] ^ K(nr)[11];
		data[12] = data[12] ^ K(nr)[12];
		data[13] = data[13] ^ K(nr)[13];
		data[14] = data[14] ^ K(nr)[14];
		data[15] = data[15] ^ K(nr)[15];
	}



	const uint8_t AES::sbox[256] = {
		0x63,0x7C,0x77,0x7B,0xF2,0x6B,0x6F,0xC5,0x30,0x01,0x67,0x2B,0xFE,0xD7,0xAB,0x76,
		0xCA,0x82,0xC9,0x7D,0xFA,0x59,0x47,0xF0,0xAD,0xD4,0xA2,0xAF,0x9C, 0xA4, 0x72, 0xC0,
		0xB7,0xFD,0x93,0x26,0x36,0x3F,0xF7,0xCC,0x34,0xA5,0xE5,0xF1,0x71,0xD8,0x31,0x15,
		0x04,0xC7,0x23,0xC3,0x18,0x96,0x05,0x9A,0x07,0x12,0x80,0xE2,0xEB,0x27,0xB2,0x75,
		0x09,0x83,0x2C,0x1A,0x1B,0x6E,0x5A,0xA0,0x52,0x3B,0xD6,0xB3,0x29,0xE3,0x2F,0x84,
		0x53,0xD1,0x00,0xED,0x20,0xFC,0xB1,0x5B,0x6A,0xCB,0xBE,0x39,0x4A,0x4C,0x58,0xCF,
		0xD0,0xEF,0xAA,0xFB,0x43,0x4D,0x33,0x85,0x45,0xF9,0x02,0x7F,0x50,0x3C,0x9F,0xA8,
		0x51,0xA3,0x40,0x8F,0x92,0x9D,0x38,0xF5,0xBC,0xB6,0xDA,0x21,0x10,0xFF,0xF3,0xD2,
		0xCD,0x0C,0x13,0xEC,0x5F,0x97,0x44,0x17,0xC4,0xA7,0x7E,0x3D,0x64,0x5D,0x19,0x73,
		0x60,0x81,0x4F,0xDC,0x22,0x2A,0x90,0x88,0x46,0xEE,0xB8,0x14,0xDE,0x5E,0x0B,0xDB,
		0xE0,0x32,0x3A,0x0A,0x49,0x06,0x24,0x5C,0xC2,0xD3,0xAC,0x62,0x91,0x95,0xE4,0x79,
		0xE7,0xC8,0x37,0x6D,0x8D,0xD5,0x4E,0xA9,0x6C,0x56,0xF4,0xEA,0x65,0x7A,0xAE,0x08,
		0xBA,0x78,0x25,0x2E,0x1C,0xA6,0xB4,0xC6,0xE8,0xDD,0x74,0x1F,0x4B,0xBD,0x8B,0x8A,
		0x70,0x3E,0xB5,0x66,0x48,0x03,0xF6,0x0E,0x61,0x35,0x57,0xB9,0x86,0xC1,0x1D,0x9E,
		0xE1,0xF8,0x98,0x11,0x69,0xD9,0x8E,0x94,0x9B,0x1E,0x87,0xE9,0xCE,0x55,0x28,0xDF,
		0x8C,0xA1,0x89,0x0D,0xBF,0xE6,0x42,0x68,0x41,0x99,0x2D,0x0F,0xB0,0x54,0xBB,0x16
	};


	inline void AES::round(uint8_t data[], uint8_t Ki[])
	{
		//byte substitute
		data[0] = sbox[data[0]];
		data[1] = sbox[data[1]];
		data[2] = sbox[data[2]];
		data[3] = sbox[data[3]];
		data[4] = sbox[data[4]];
		data[5] = sbox[data[5]];
		data[6] = sbox[data[6]];
		data[7] = sbox[data[7]];
		data[8] = sbox[data[8]];
		data[9] = sbox[data[9]];
		data[10] = sbox[data[10]];
		data[11] = sbox[data[11]];
		data[12] = sbox[data[12]];
		data[13] = sbox[data[13]];
		data[14] = sbox[data[14]];
		data[15] = sbox[data[15]];

		//Diffusion
		Diffuse(data);

		//add Ki
		data[0] = data[0] ^ Ki[0];
		data[1] = data[1] ^ Ki[1];
		data[2] = data[2] ^ Ki[2];
		data[3] = data[3] ^ Ki[3];
		data[4] = data[4] ^ Ki[4];
		data[5] = data[5] ^ Ki[5];
		data[6] = data[6] ^ Ki[6];
		data[7] = data[7] ^ Ki[7];
		data[8] = data[8] ^ Ki[8];
		data[9] = data[9] ^ Ki[9];
		data[10] = data[10] ^ Ki[10];
		data[11] = data[11] ^ Ki[11];
		data[12] = data[12] ^ Ki[12];
		data[13] = data[13] ^ Ki[13];
		data[14] = data[14] ^ Ki[14];
		data[15] = data[15] ^ Ki[15];
	}

	inline void AES::Diffuse(uint8_t state[])
	{
		uint8_t newState[16];

		newState[0] = mulBy2(state[0]) ^ mulBy3(state[5])
			^ state[10] ^ state[15];
		newState[1] = state[0] ^ mulBy2(state[5])
			^ mulBy3(state[10]) ^ state[15];
		newState[2] = state[0] ^ state[5]
			^ mulBy2(state[10]) ^ mulBy3(state[15]);
		newState[3] = mulBy3(state[0]) ^ state[5]
			^ state[10] ^ mulBy2(state[15]);

		newState[4] = mulBy2(state[4]) ^ mulBy3(state[9])
			^ state[14] ^ state[3];
		newState[5] = state[4] ^ mulBy2(state[9])
			^ mulBy3(state[14]) ^ state[3];
		newState[6] = state[4] ^ state[9]
			^ mulBy2(state[14]) ^ mulBy3(state[3]);
		newState[7] = mulBy3(state[4]) ^ state[9]
			^ state[14] ^ mulBy2(state[3]);

		newState[8] = mulBy2(state[8]) ^ mulBy3(state[13])
			^ state[2] ^ state[7];
		newState[9] = state[8] ^ mulBy2(state[13])
			^ mulBy3(state[2]) ^ state[7];
		newState[10] = state[8] ^ state[13]
			^ mulBy2(state[2]) ^ mulBy3(state[7]);
		newState[11] = mulBy3(state[8]) ^ state[13]
			^ state[2] ^ mulBy2(state[7]);


		newState[12] = mulBy2(state[12]) ^ mulBy3(state[1])
			^ state[6] ^ state[11];
		newState[13] = state[12] ^ mulBy2(state[1])
			^ mulBy3(state[6]) ^ state[11];
		newState[14] = state[12] ^ state[1]
			^ mulBy2(state[6]) ^ mulBy3(state[11]);
		newState[15] = mulBy3(state[12]) ^ state[1]
			^ state[6] ^ mulBy2(state[11]);

		for (int i = 0; i < 16; i++)
		{
			state[i] = newState[i];
		}

	}

	inline void AES::shiftRows(uint8_t state[])
	{
		uint8_t newState[16];
		newState[0] = state[0];
		newState[1] = state[5];
		newState[2] = state[10];
		newState[3] = state[15];

		newState[4] = state[4];
		newState[5] = state[9];
		newState[6] = state[14];
		newState[7] = state[3];

		newState[8] = state[8];
		newState[9] = state[13];
		newState[10] = state[2];
		newState[11] = state[7];

		newState[12] = state[12];
		newState[13] = state[1];
		newState[14] = state[6];
		newState[15] = state[11];
		for (int i = 0; i < 16; i++)
		{
			state[i] = newState[i];
		}
	}

	inline uint8_t AES::mulBy2(uint8_t val)
	{
		if (val & 0x80)
		{
			val <<= 1;
			val ^= 0x1B;
		}
		else
		{
			val <<= 1;
		}
		return val;
	}

	inline uint8_t AES::mulBy3(uint8_t val)
	{
		return val^mulBy2(val);
	}

	uint32_t AES::g(uint32_t w, uint8_t RC)
	{
		uint8_t x3 = (w >> 24) & 0xff;
		uint8_t x2 = (w >> 16) & 0xff;
		uint8_t x1 = (w >> 8) & 0xff;
		uint8_t x0 = w & 0xff;

		uint8_t t = x0;
		x0 = x1;
		x1 = x2;
		x2 = x3;
		x3 = t;

		/*uint8_t t = x3;
		x3 = x2;
		x2 = x1;
		x1 = x0;
		x0 = t;*/

		x0 = sbox[x0];
		x1 = sbox[x1];
		x2 = sbox[x2];
		x3 = sbox[x3];

		x0 = x0^RC;

		w = x0;
		w |= (x1 << 8);
		w |= (x2 << 16);
		w |= (x3 << 24);

		return w;
	}


	uint32_t AES::h(uint32_t w)
	{
		uint8_t v0 = w & 0xff;
		uint8_t v1 = (w >> 8) & 0xff;
		uint8_t v2 = (w >> 16) & 0xff;
		uint8_t v3 = (w >> 24) & 0xff;

		v0 = sbox[v0];
		v1 = sbox[v1];
		v2 = sbox[v2];
		v3 = sbox[v3];

		w = v0;
		w |= (v1 << 8);
		w |= (v2 << 16);
		w |= (v3 << 24);
		return w;
	}
}