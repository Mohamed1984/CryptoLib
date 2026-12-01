#include "stdafx.h"
#include "TestPasswordOrganizer.h"
#include <PasswordOrganizer.h>
#include <SimplePRNG.h>
#include <vector>
#include <DynamicMemoryStream.h>

using namespace std;
using namespace Amaan;


TestPasswordOrganizer::TestPasswordOrganizer()
{
}


TestPasswordOrganizer::~TestPasswordOrganizer()
{
}

bool TestPasswordOrganizer::Test()
{
	SimplePRNG r;

	

	std::vector<string> passwords{u8"Pass1",u8"P%%2",
	u8"WERUIOON",u8"GFDRET",u8"pwqrtyu8"};

	uint8_t h1[256 / 8];

	uint8_t h2[256 / 8];

	DynamicMemoryStream ser;

	{
		PasswordOrganizer p(Mode_3_From_5);
		p.SetupPasswords(passwords, r);

		p.ProvidePassword(u8"Pass1", 0);
		p.ProvidePassword(u8"P%%2", 1);
		p.ProvidePassword(u8"WERUIOON", 2);

		p.GetPasswordHash(h1);

		p.SavePasswordHelpData(ser);
	}

	{
		PasswordOrganizer p(Mode_3_From_5);
		//p.SetupPasswords(passwords, r);

		ser.Seek(0);
		p.LoadPasswordHelpData(ser);

		p.ProvidePassword(u8"Pass1", 0);
		p.ProvidePassword(u8"GFDRET", 3);
		p.ProvidePassword(u8"pwqrtyu8", 4);

		p.GetPasswordHash(h2);
	}

	//compare the two

	for (int i = 0; i < 256 / 8; i++)
	{
		if (h1[i] != h2[i])
			return false;
	}
	return true;
}
