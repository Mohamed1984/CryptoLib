#pragma once
#include "TestBase.h"
class TestPasswordOrganizer :
	public TestBase
{
public:
	TestPasswordOrganizer();
	~TestPasswordOrganizer();

	// Inherited via TestBase
	virtual bool Test() override;
};

