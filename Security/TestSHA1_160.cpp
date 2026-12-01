#include "stdafx.h"
#include "TestSHA1_160.h"
#include <SHA1_160.h>
#include <fstream>
#include <iostream>

using namespace std;
using namespace Amaan;


TestSHA1_160::TestSHA1_160()
{
}


TestSHA1_160::~TestSHA1_160()
{
}

bool TestSHA1_160::Test()
{
	std::basic_ifstream<uint8_t> file("E:\\Desktop\\Virtual Machine.rar", ios::binary | ios::beg);


	SHA1_160 hash;

	uint8_t buffer[64*1024];

	do {

		file.read(buffer, 64*1024);
		int count = file.gcount();

		hash.WriteData(buffer, count);

	} while (file.eof() == false);

	hash.EndData();

	uint8_t key[160 / 8];

	hash.GetHashResult(key);

	for (int i = 0; i < 160 / 8; i++)
	{
		cout << hex << (int)key[i];
	}
	cout << endl;
	return false;
}
