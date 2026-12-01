#pragma once
#include "SHA3.h"

namespace Amaan {
	class SHA3_512 :
		public virtual SHA3
	{
	public:
		SHA3_512();
		virtual ~SHA3_512();

	protected:
		uint8_t segmentBuffer[576 / 8];
		// Inherited via SHA3
		virtual int C() override;
		virtual const int d() override;
	};
}
