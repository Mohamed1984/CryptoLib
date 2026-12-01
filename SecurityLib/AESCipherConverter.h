#pragma once
#include "AESConverter.h"
#include "RNG.h"
namespace Amaan {
	class AESCipherConverter :
		public AESConverter
	{
	public:
		AESCipherConverter(BlockCipher& b, RNG& rng);
		virtual ~AESCipherConverter();

		// Inherited via AESConverter
		virtual void operator()(InputStream & in, OutputStream & out) override;

	protected:
		RNG& random;
	};

}