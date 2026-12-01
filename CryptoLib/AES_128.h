#pragma once
#include "AES.h"
namespace Amaan {
	class AES_128 :
		public AES
	{
	public:
		AES_128();
		virtual ~AES_128();

		// Inherited via AES
		virtual void SetKey(const uint8_t Key[])  override;

	protected:
		//no. of rounds
		const static int nr = 10;
		//128-bit key
		uint32_t Key[4];
		//128-bit subKeys
		uint8_t Kis[nr + 1][16];

		virtual int numberOfRounds() override;
		virtual uint8_t * K(int index) override;

		inline void formSubKeys();
	};
}
