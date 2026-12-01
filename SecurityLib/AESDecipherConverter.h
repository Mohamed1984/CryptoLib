#pragma once
#include "AESConverter.h"

namespace Amaan {
	class AESDecipherConverter :
		public AESConverter
	{
	public:
		AESDecipherConverter(BlockCipher& b);
		virtual ~AESDecipherConverter();

		// Inherited via AESConverter
		virtual void operator()(InputStream & in, OutputStream & out) override;
	};
}
