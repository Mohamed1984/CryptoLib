#pragma once
#include "LongInteger.h"
using namespace Amaan;


class InfInt;

typedef LongInteger<128> LInt;

class TestLongInteger
{
public:
	TestLongInteger();
	~TestLongInteger();

	bool Test();

	void setTo(InfInt& a, LInt& b);

	bool TestEqual(InfInt& a, LInt& b);

	void printOp(LInt& a1, LInt& b1, LInt& c1, InfInt& a2,InfInt& b2,InfInt& c2 );
};

