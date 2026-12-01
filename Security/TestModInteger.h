#pragma once

#include "LongInteger.h"
#include "ModInteger.h"

class InfInt;

typedef ModInteger<128> ModInt;

class TestModInteger
{
public:
	TestModInteger();

	~TestModInteger();

	bool Test();

	void setTo(InfInt& a, ModInt& b);

	bool TestEqual(InfInt& a, ModInt& b);

	void printOp(ModInt& a1, ModInt& b1, ModInt& c1, InfInt& a2, InfInt& b2, InfInt& c2);
};

