#include "stdafx.h"
#include "TestCombinationGenerator.h"
#include <CombinationGenerator.h>
#include <iostream>

using namespace std;

using namespace Amaan;


TestCombinationGenerator::TestCombinationGenerator()
{
}


TestCombinationGenerator::~TestCombinationGenerator()
{
}

bool TestCombinationGenerator::Test()
{
	const int n = 6;
	const int m = 4;
	CombinationGenerator g(n,m);

	auto perms = g.GetCount();

	for (int i = 0; i < perms; i++)
	{
		for (int j = 0; j < m; j++)
			cout << g[j] << "\t";
		cout << endl;
		g.Next();
	}

	return true;
}
