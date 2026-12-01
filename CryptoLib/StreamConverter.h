#pragma once
#include "InputStream.h"
#include "OutputStream.h"

namespace Amaan {
	class StreamConverter
	{
	public:
		StreamConverter();
		virtual ~StreamConverter();

		virtual void operator()(InputStream& in, OutputStream& out) = 0;
	};

}