#include "stdafx.h"
#include "PrimeGeneratorTest.h"
#include "PrimeGenerator.h"
#include <SimplePRNG.h>

using namespace Amaan;


typedef LongInteger<1024> LInt;
typedef ModInteger<1024> MInt;
typedef PrimeGenerator<1024> PrimeGen;

PrimeGeneratorTest::PrimeGeneratorTest()
{
}


PrimeGeneratorTest::~PrimeGeneratorTest()
{
}

bool PrimeGeneratorTest::Test()
{
	SimplePRNG ran;
	
	PrimeGen gen;

	LInt x= gen.Generate(ran,1024);
	

	

	return true;
}
