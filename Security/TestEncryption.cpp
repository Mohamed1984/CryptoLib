#include "stdafx.h"
#include "TestEncryption.h"
#include "KeyPairGenerator.h"
#include "RSA.h"
#include <iostream>
#include <ctime>
#include <SimplePRNG.h>

using namespace std;
using namespace Amaan;

#define WSIZE 2048
#define MESSAGE_LENGTH (32*1024)

typedef LongInteger<WSIZE> LInt;
typedef ModInteger<WSIZE> MInt;

TestEncryption::TestEncryption()
{
}


TestEncryption::~TestEncryption()
{
}

bool TestEncryption::Test()
{
	
		LInt p, q;

		p = "143794664712675205911488750903888492845437177952945152486938569450582996036993169678944623763978053256640433136201680919360769274383705655841374822629192918792930700704421539756656917938047369798224975420044377093840129033768637156916559105403410621096474201167952190222061304991679031696817866845254772385103";

		q = "168948979446568549128904872359202136889988758063389262498988342580702469937826651790256027874811507382237501956442022725171767245391157370751435469567304073526554415932826314524753550380801279222674314583726076156018428627498219458277467205217655415884184878450088019895339673518002768519032287295752509057013";

		

		



		LInt n, phi;

		n = p*q;

		//MInt pm = MInt(P, p), qm = MInt(P, q), nm = MInt(P, n);

		//nm = pm*qm;

		//n = (LInt)nm;

		//LInt qu, r;
		//n.FullDivision(p,qu,r);

		LInt one;

		one = 1;

		LInt t1 = q - one;

		phi = (p - one)*t1;


		LInt d = 3;

		MInt dmod = MInt(n, d);
		MInt emod =IntTools<WSIZE>::GetInverse(dmod);

		LInt e = emod;

		///MInt x = MInt(n, one);
		//LInt a;

		//a = "644446022428709";

		//x = 2;
		//x = x.Power(phi);

		//int cc = 1;
	
	
	/*
	//privateKey.p = 3;
	//privateKey.q = 11;

	//publicKey.n = 77;
	//publicKey.d = 7;
	LInt e;

	{
		LInt n = privateKey.p*privateKey.q;
		{
			LInt z1, z2, z3;
			IntTools<WSIZE>::CalcGCD(privateKey.p, privateKey.q, z1, z2, z3);

			int cc = 0;
		}

		LInt one;
		one = 1;
		LInt p_1 = privateKey.p - one;
		LInt q_1 = privateKey.q - one;

		LInt phi_n = p_1*q_1;

		LInt t4;
		t4 = privateKey.p*privateKey.q - privateKey.p - privateKey.q - phi_n + one;
		LInt d;

		d = publicKey.d;

		MInt dmod = MInt(phi_n, d);

		MInt emod = dmod;

		IntTools<WSIZE>::GetInverse(dmod, emod);

		e = (LInt)emod;

		auto r = dmod*emod;

		MInt x = MInt(publicKey.n, publicKey.d);

		x = 6;

		x = x.Power(dmod);
		x = x.Power(emod);


		cout << "d=" << (string)d << endl;
		cout << "e=" << (string)e << endl;

		auto t1 = publicKey.d*e;

		MInt t2 = MInt(phi_n, t1);


		cout << "n  =" << (string)publicKey.n << endl;

		cout <<"phi="<< (string)phi_n << endl;
		LInt z = 3;

		MInt zmod = MInt(n, z);

		phi_n = 100;
		MInt phimod = MInt(n, phi_n);

		zmod = zmod.Power(phimod);

		int cc = 1;
	}
	*/
	KeyPairGenerator<WSIZE> gen;

	SimplePRNG ran;

	//ran.seed(time(nullptr));

	cout << "Generating Keys.........." << endl;
	//gen.GenerateKeys(ran);
	cout << "Keys Generated.........." << endl;

	auto publicKey = gen.GetPublicKey();
	auto privateKey = gen.GetPrivateKey();

	//cout << (string)privateKey.p << endl;
	//cout << (string)privateKey.q << endl;
	publicKey.d = d;
	publicKey.n = n;

	privateKey.p = p;
	privateKey.q = q;

	RSA<WSIZE> rsa;

	uint8_t data[MESSAGE_LENGTH] = "This is plain text. This is text to be encrypted";
	for (int i = 0; i < MESSAGE_LENGTH; i++)
	{
		data[i] = rand();
	}

	uint8_t encData[MESSAGE_LENGTH];

	uint8_t decData[MESSAGE_LENGTH];

	int blockCount = MESSAGE_LENGTH * 8 / WSIZE;
	int maskLength = blockCount / sizeof(uint64_t);
	if (blockCount % sizeof(uint64_t) > 0)
	{
		maskLength++;
	}

	uint64_t* mask = new uint64_t[maskLength];

	for (int i = 0; i < maskLength; i++)
	{
		mask[i] = 0;
	}
	
	rsa.Encrypt(data, MESSAGE_LENGTH, encData, publicKey, mask);

	rsa.Decrypt(encData, MESSAGE_LENGTH, decData, publicKey, privateKey,mask);

	for (int i = 0; i < MESSAGE_LENGTH; i++)
	{
		if (data[i] != decData[i])
		{
			cout << "Incorrect decrypted data" << endl;
			break;
		}
	}


	cout << "Decrypted Text" << decData << endl;
	delete[] mask;

	int cc = 1;
	//char c;
	//cin >> c;

	return true;
}
