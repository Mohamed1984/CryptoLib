#pragma once
#include "basic.h"
#include "AES.h"
namespace Amaan {
	class AES_256 : public virtual AES
	{
	public:
		AES_256();
		virtual ~AES_256();

		void SetKey(const uint8_t K256[]);

	private:
		//no. of rounds
		const static int nr = 14;
		//256-bit key
		uint32_t Key[8];
		//128-bit subKeys
		uint8_t Kis[nr + 1][16];
		inline void formSubKeys();

		// Inherited via AES
		virtual int numberOfRounds() override;
		virtual uint8_t * K(int index) override;
	};

}