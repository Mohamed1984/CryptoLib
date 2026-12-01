#pragma once
#include "TestBase.h"


class TestRSAConverter :
	public TestBase
{
public:
	TestRSAConverter();
	~TestRSAConverter();

	// Inherited via TestBase
	virtual bool Test() override;
};

