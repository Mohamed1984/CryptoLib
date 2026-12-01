#include "stdafx.h"
#include "TestMontgomery.h"
#include <SimplePRNG.h>

using namespace std;
using namespace Amaan;


#define BIT_COUNT 128

typedef LongInteger<BIT_COUNT> LInt;
typedef ModInteger<BIT_COUNT> MInt;

TestMontgomery::TestMontgomery()
{
}


TestMontgomery::~TestMontgomery()
{
}

bool TestMontgomery::Test()
{
	for (int k = 1; k < 20; k++)
	{
		LInt p, q;

		p = "13901059689599287151";

		q = "17303323868972937893";

		LInt n, phi;

		n = p*q;

		//MInt pm = MInt(P, p), qm = MInt(P, q), nm = MInt(P, n);

		//nm = pm*qm;

		//n = (LInt)nm;

		LInt one;

		one = 1;

		LInt t1 = q - one;

		phi = (p - one)*t1;

		MInt xm = MInt(n, p);

		LInt x1 = 0, x2 = 0, xr1 = 0, xr2 = 0;

		//x1 = "984623313123543455456564635320964"; x2 = "4321654456464534534534523237845654";
		SimplePRNG rand;

		//rand.seed(time(nullptr));

		x1.GenerateRandomly(rand);	x2.GenerateRandomly(rand);

		xm = x1;

		xr2 = (LInt)(MInt(n, x1)*MInt(n, x1)*MInt(n, x1));

		MontData<BIT_COUNT> data;

		IntTools<BIT_COUNT>::InitMontgomeryMul(xm.GetP(), data);

		x1 = IntTools<BIT_COUNT>::MontQualify(x1, data);

		x2 = IntTools<BIT_COUNT>::MontQualify(x2, data);

		IntTools<BIT_COUNT>::MontMultiply(xr1, x1, x1, data);

		IntTools<BIT_COUNT>::MontMultiply(xr1, xr1, x1, data);

		xr1 = IntTools<BIT_COUNT>::MontUnQualify(xr1, data);

		//LInt phi1 = { 0xff,0,0,0 };
		//phi= "646351345646546578321244645453";

		//phi = phi1;

		MInt phim = MInt(n, phi);

		auto result = IntTools<BIT_COUNT>::MontPower(xm, phim, data);

		xm = xm.Power(phim);
		//result = IntTools<BIT_COUNT>::MontUnQualify(result, data);

		int cc = 1;

	}
	

	return true;
}
