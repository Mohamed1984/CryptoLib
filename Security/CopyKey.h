#pragma once
#include "TestBase.h"
#include <fstream>

class CopyKey :
	public TestBase
{
public:
	CopyKey();
	~CopyKey();

	bool Test();

private:

	void writeArray(std::ofstream& out, uint8_t buffer[], int size);
};

