#pragma once
#include "TestBase.h"
class TestAESFilter :
	public TestBase
{
public:
	TestAESFilter();
	~TestAESFilter();

	// Inherited via TestBase
	virtual bool Test() override;
};

