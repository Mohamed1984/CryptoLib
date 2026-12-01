#pragma once
#include "TestBase.h"
class TestKeyExport :
	public TestBase
{
public:
	TestKeyExport();
	~TestKeyExport();

	// Inherited via TestBase
	virtual bool Test() override;
};

