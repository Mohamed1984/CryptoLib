#pragma once
#include "SHA3.h"

namespace Amaan {
	class SHA3_256 :
		public SHA3
	{
	public:
		SHA3_256();
		virtual ~SHA3_256();


	private:
		uint8_t segmentBuffer[(1600 - 512) / 8];
		// Inherited via SHA3
		virtual int C() override;
		virtual const int d() override;
	};

}