#include "stdafx.h"
#include "TestFortuna.h"
#include <FortunaPRNG.h>
#include <ctime>
#define DATA_LEN	1024

using namespace Amaan;


TestFortuna::TestFortuna()
{
}

TestFortuna::~TestFortuna()
{
}

bool TestFortuna::Test()
{
	FortunaPRNG rng;
	time_t t=time(nullptr);
	rng.AddRandomEvent(0, 0, (uint8_t*)&t, sizeof(time_t));

	uint8_t seed[32] = { 89,128,201,20,67,87,54,34,98,45,62
	,56,1,2,3,4,5,6,7,8,9,10,11,1,20,53,32,21,28,98,42,90};

	rng.AddRandomEvent(0, 0, seed, 32);

	rng.AddRandomEvent(0, 0, seed, 32);

	uint8_t data[DATA_LEN];

	rng.GenerateRandomBytes(data, DATA_LEN);


	return false;
}
