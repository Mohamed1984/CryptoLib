#pragma once
class TestBase
{
public:
	TestBase();
	~TestBase();

	virtual bool Test() = 0;
};

