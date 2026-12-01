#include "stdafx.h"
#include "TestModInteger.h"
#include <iostream>


#include "InfInt.h"

using namespace std;

TestModInteger::TestModInteger()
{
}


TestModInteger::~TestModInteger()
{
}


bool TestModInteger::Test()
{
	auto P = LInt{ 1234, 6543, 7865, 432213 };
	auto Pp1 = P + P;
	InfInt P1;
	auto temp = ModInt(Pp1, P);
	setTo(P1, temp);

	//test conversion to string
	{
		ModInt q(P, LInt{ 5678, 7899, 6543, 7899 });

		string qstr = (string)q;
	}
	ModInt a(P, LInt{ 2500005, 200, 109, 6675670 }) , b(P,{ 245670000, 160, 170, 39890 }), c(P,LInt());

	InfInt a1, b1, c1;
	setTo(a1, a);
	setTo(b1, b);

	c = a + b;
	
	c1 = a1 + b1;
	c1 = c1%P1;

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
	if (TestEqual(c1, c) == false)
	{
		cout << "addition Test Failed" << endl;
		printOp(a, b, c, a1, b1, c1);
	}

	c = a - b;
	c1 = a1 - b1;
	c1 = c1 % P1;
	if (TestEqual(c1, c) == false)
	{
		cout << "subtraction Test Failed" << endl;
		printOp(a, b, c, a1, b1, c1);
	}

	ModInt d(P, LInt{ 20087, 3686573,678,54433 }), e(P, LInt{ 1671, 58455,433,2146 }), f(P,LInt());

	InfInt d1, e1, f1;
	setTo(d1, d);
	setTo(e1, e);

	f = d*e;
	f1 = d1*e1;
	f1 = f1%P1;

	if (TestEqual(f1, f) == false)
	{
		cout << "multiply Test Failed" << endl;
		printOp(d, e, f, d1, e1, f1);
	}
	



	a = ModInt(P,LInt{ 43,5678,8754,987 });
	b = ModInt(P,LInt{ 10,0,0,0,0 });
	setTo(a1, a);
	setTo(b1, b);

	c = a.Power(b);
	c1 = a1*a1*a1*a1*a1*a1*a1*a1*a1*a1;
	c1 = c1%P1;

	printOp(a, b, c, a1, b1, c1);

	if (TestEqual(c1, c) == false)
	{
		cout << "Power Test Failed" << endl;
		printOp(a, b, c, a1, b1, c1);
	}


	return 0;
}

void TestModInteger::setTo(InfInt& a, ModInt& b)
{
	string s = (string)b;
	a = s.c_str();
}

bool TestModInteger::TestEqual(InfInt& a, ModInt& b)
{
	string s = (string)b;
	InfInt bi = s.c_str();

	if (bi == a)
		return true;
	else
		return false;
}

void TestModInteger::printOp(ModInt& a1, ModInt& b1, ModInt& c1, InfInt& a2, InfInt& b2, InfInt& c2)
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
