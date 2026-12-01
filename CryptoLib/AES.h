#pragma once

#include "basic.h"

namespace Amaan {
	class AES
	{
	public:
		AES();
		virtual ~AES();

		//set the key
		virtual void SetKey(const uint8_t Key[]) = 0;

		//processes 128-bit of data
		void Process(uint8_t data[]);

	protected:

		//return number of rounds
		virtual int numberOfRounds() = 0;

		//return subkey index
		virtual uint8_t* K(int index) = 0;

		const static uint8_t sbox[256];

		inline void round(uint8_t data[], uint8_t Ki[]);

		inline void Diffuse(uint8_t state[]);

		inline void shiftRows(uint8_t state[]);

		inline uint8_t mulBy2(uint8_t val);

		inline uint8_t mulBy3(uint8_t val);

		uint32_t g(uint32_t w, uint8_t RC);

		uint32_t h(uint32_t w);
	};
}

