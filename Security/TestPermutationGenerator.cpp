#include "stdafx.h"
#include "TestPermutationGenerator.h"
#include <PermutationGenerator.h>
#include <iostream>

using namespace std;
using namespace Amaan;


TestPermutationGenerator::TestPermutationGenerator()
{
}


TestPermutationGenerator::~TestPermutationGenerator()
{
}

bool TestPermutationGenerator::Test()
{
	const int M = 4;
	PermutationGenerator p(M);

	auto perms = p.GetCount();

	for (int i = 0; i < perms; i++)
	{
		for (int j = 0; j < M; j++)
			cout << p[j] << "\t";
		cout << endl;
		p.Next();
	}
	
	return false;
}
