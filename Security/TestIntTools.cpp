#include "stdafx.h"
#include "TestIntTools.h"
#include "IntTools.h"
#include <SimplePRNG.h>
#include <iostream>

using namespace std;


using namespace Amaan;

typedef IntTools<1024>::LInt LInt;
typedef IntTools<1024>::MInt MInt;

TestIntTools::TestIntTools()
{
}


TestIntTools::~TestIntTools()
{
}

bool TestIntTools::Test()
{
	{
		LInt a = 5;
		LInt b = 36;

		LInt d, m, n;

		IntTools<1024>::CalcGCD(a, b, d, m, n);

		cout << "Common Divisor" << (string)d << endl;
		cout << "m" << (string)(m) << endl;
		cout << "n" << (string)(n) << endl;

		auto residue = m*a - n*b;

		int cc = 1;
	}

	{
		SimplePRNG random;
		LInt ran;
		for (int k = 0; k < 10; k++)
		{
			ran.GenerateRandomly(random);
			LInt a = ran;

			ran.GenerateRandomly(random);
			LInt b =  ran;

			LInt d;
			LInt m = 0, n = 0;

			IntTools<1024>::CalcGCD(a, b, d, m, n);

			cout << "Common Divisor" << (string)d << endl;
			cout << "m" << (string)m << endl;
			cout << "n" << (string)n << endl;
			
			auto result = m*a - n*b;
			cout << "result" << (string)result << endl;

			if (result != d)
			{
				return false;
			}
		}
		int cc = 1;
	}


	{
		SimplePRNG random;
		LInt ran;
		for (int k = 0; k < 1; k++)
		{
			ran.GenerateRandomly(random);
			LInt P = ran;

			ran.GenerateRandomly(random);
			LInt a = ran;

			ran.GenerateRandomly(random);
			LInt b = ran;

			if (b < a)
			{
				P = b;
				b = a;
				a = P;
			}
			P = a;

			LInt d;
			LInt m =0, n =0;

			IntTools<1024>::CalcGCD(a, b, d, m, n);

			cout << "Common Divisor" << (string)d << endl;
			cout << "m" << (string)m << endl;
			cout << "n" << (string)n << endl;

			auto result = m*a - n*b;
			cout << "result" << (string)result << endl;
		}
		int cc = 1;
	}

	{
		SimplePRNG random;
		for (int i = 0; i < 10; i++)
		{
			LInt ran;

			ran.GenerateRandomly(random);
			LInt P = ran;

			//P = 4;
			ran.GenerateRandomly(random);
			LInt a = ran;
			//a.SetBit(0, true);

			//a = 3;

			MInt x = MInt(P, a);
			MInt inv = x;

			inv = IntTools<1024>::GetInverse(x);

			MInt res = x*inv;

			std::cout << "Result-->" << (string)inv << endl;
			std::cout << "x*xinv" << (string)res << endl << endl;

			int cc = 1;
		}
	}
	return true;
	int cc = 1;
}
