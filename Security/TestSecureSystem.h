#pragma once
#include "TestBase.h"
class TestSecureSystem :
	public TestBase
{
public:
	TestSecureSystem();
	~TestSecureSystem();

	// Inherited via TestBase
	virtual bool Test() override;
};

