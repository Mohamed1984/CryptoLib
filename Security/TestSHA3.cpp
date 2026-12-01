#include "stdafx.h"
#include "TestSHA3.h"
#include <SHA3_512.h>
#include <SHA3_256.h>
#include <fstream>
#include <iostream>

using namespace std;


using namespace Amaan;


TestSHA3::TestSHA3()
{
}


TestSHA3::~TestSHA3()
{
}

bool TestSHA3::Test()
{
	Test1();

	return false;

	std::basic_ifstream<uint8_t> file("E:\\programming\\depends22_x86.zip",ios::binary|ios::beg);

	SHA3_512 hash;

	uint8_t buffer[1024];
	

	do {

		file.read(buffer, 1024);
		int count=file.gcount();

		hash.WriteData(buffer, count);

	} while (file.eof() == false);

	hash.EndData();

	uint8_t key[512 / 8];

	hash.GetHashResult(key);

	for (int i = 0; i < 512 / 8; i++)
	{
		cout << hex << (int)key[i];
	}
	cout << endl;
	return false;
}

bool TestSHA3::Test1()
{
	{
		SHA3_512 hash;

		uint8_t buffer[1024] = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";

		hash.WriteData(buffer, 448/8);
		hash.EndData();

		uint8_t key[512 / 8];

		hash.GetHashResult(key);

		for (int i = 0; i < 512 / 8; i++)
		{
			cout << hex << (int)key[i];
		}
		cout << endl;
	}
	{
		SHA3_256 hash;

		uint8_t buffer[1024] = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";

		hash.WriteData(buffer, 448 / 8);
		hash.EndData();

		uint8_t key[256 / 8];

		hash.GetHashResult(key);

		for (int i = 0; i < 256 / 8; i++)
		{
			cout << hex << (int)key[i];
		}
		cout << endl;
	}
	return false;
}
