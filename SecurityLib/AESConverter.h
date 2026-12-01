#pragma once
#include "StreamConverter.h"
#include "BlockCipher.h"
namespace Amaan {
	class AESConverter :
		public StreamConverter
	{
	public:
		AESConverter(BlockCipher& b);
		virtual ~AESConverter();

	protected:
		BlockCipher& cipher;
	};

}