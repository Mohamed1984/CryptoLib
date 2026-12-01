#include "stdafx.h"
#include "TestLongInteger.h"
#include "InfInt.h"
#include "LongInteger.h"
#include <iostream>
#include "ModInteger.h"

#include "InfInt.h"

using namespace std;
using namespace Amaan;

typedef ModInteger<128> ModInt;


TestLongInteger::TestLongInteger()
{
}


TestLongInteger::~TestLongInteger()
{
}

bool TestLongInteger::Test()
{
	//test conversion to string
	{
		LInt q{ 200, 0, 0, 0 };

		string qstr = (string)q;
	}
	LInt a{ 255, 200, 109, 60 }, b{ 250, 160, 170, 30 }, c;
	
	InfInt a1, b1, c1;
	setTo(a1, a);
	setTo(b1, b);
	
	c = a + b;
	c1 = a1 + b1;
	{
		cout << (string)a << endl
			<< a1 << endl;

		cout << endl;

		cout << (string)b << endl
			<< b1 << endl;

		cout << endl;

		cout << (string)c << endl
			<< c1 << endl;
	}
	if (TestEqual(c1, c)==false)
	{
		cout << "addition Test Failed"<<endl;
	}

	c = a - b;
	c1 = a1 - b1;
	if (TestEqual(c1, c) == false)
	{
		cout << "subtraction Test Failed" << endl;
	}

	LInt d{ 0xffffffff, 0xffffffff }, e{ 0xffffffff, 0xffffffff }, f;

	InfInt d1, e1, f1;
	setTo(d1, d);
	setTo(e1, e);
	
	f = d*e;
	f1 = d1*e1;

	if (TestEqual(f1, f) == false)
	{
		cout << "multiply Test Failed" << endl;
		printOp(d, e, f, d1, e1, f1);
	}
	d = LInt{ 23456, 432324, 34534, 23213 };
	e = LInt{ 3543534, 567, 32424, 32 };
	setTo(d1, d);
	setTo(e1, e);

	f = d/e;
	f1 = d1/e1;

	if (TestEqual(f1, f) == false)
	{
		cout << "Divide Test Failed" << endl;
		printOp(d, e, f, d1, e1, f1);
	}

	f = d % e;
	f1 = d1 % e1;

	if (TestEqual(f1, f) == false)
	{
		cout << "Modulus Test Failed" << endl;
		printOp(d, e, f, d1, e1, f1);
	}

	a = LInt{ 1, 4567, 534, 9054 };
	b = LInt{ 3, 564, 432, 9054 };
	d = LInt{ 1, 4567, 534, 9054 };

	bool r1 = a > b;
	bool r2 = a < b;
	bool r3 = a == b;
	bool r4 = b > a;
	bool r5 = b < a;
	bool r6 = b == a;
	bool r7 = a >= b;
	bool r8 = a <= d;
	bool r9 = a == d;
	bool r10 = a >= d;
	bool r11 = a < b;

	a = LInt{ 43};
	b = LInt{ 10 };
	setTo(a1, a);
	setTo(b1, b);

	c = a.Power(b);
	c1 = a1*a1*a1*a1*a1*a1*a1*a1*a1*a1;

	printOp(a, b, c, a1, b1, c1);

	if (TestEqual(c1, c) == false)
	{
		cout << "Power Test Failed" << endl;
		printOp(a, b, c, a1, b1, c1);
	}

	//test shift
	d = LInt{ 23456, 432324, 34534, 23213 };
	e = LInt{ 3543534, 567, 32424, 32 };
	setTo(d1, d);
	setTo(e1, e);

	LInt two = 2;
	LInt t1 = d*two;
	f = (d << 2) - t1;
	f = d >> 35;
	f = f << 35;
	f = d - f;

	return 0;
}

void TestLongInteger::setTo(InfInt& a, LInt& b)
{
	string s = (string)b;
	a = s.c_str();
}

bool TestLongInteger::TestEqual(InfInt& a, LInt& b)
{
	string s = (string)b;
	InfInt bi = s.c_str();

	if (bi == a)
		return true;
	else
		return false;
}

void TestLongInteger::printOp(LInt& a1, LInt& b1, LInt& c1, InfInt& a2, InfInt& b2, InfInt& c2)
{
	cout << (string)a1 << endl
		<< a2 << endl;

	cout << endl;

	cout << (string)b1 << endl
		<< b2 << endl;

	cout << endl;

	cout << (string)c1 << endl
		<< c2 << endl;
}
