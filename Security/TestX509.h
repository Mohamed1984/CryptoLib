#pragma once
#include "TestBase.h"
class TestX509 : public TestBase
{
public:
	TestX509();
	~TestX509();

	// Inherited via TestBase
	virtual bool Test() override;
};

