#include "stdafx.h"
#include "TestRSAConverter.h"
#include <RSAEncryptionConverter.h>
#include <RSADecryptionConverter.h>
#include <FileInputStream.h>
#include <FileOutputStream.h>
#include <SimplePRNG.h>
#include <ModInteger.h>

#define BIT_SIZE 2048

using namespace Amaan;

typedef LongInteger<BIT_SIZE> LInt;
typedef ModInteger<BIT_SIZE> MInt;


TestRSAConverter::TestRSAConverter()
{
}


TestRSAConverter::~TestRSAConverter()
{
}

bool TestRSAConverter::Test()
{
	SimplePRNG r;

	wchar_t fileName[] = L"J:\\t1.txt";

	PublicKey<BIT_SIZE> publicKey;
	PrivateKey<BIT_SIZE> privateKey;
	{
		LInt p, q;

		p = "143794664712675205911488750903888492845437177952945152486938569450582996036993169678944623763978053256640433136201680919360769274383705655841374822629192918792930700704421539756656917938047369798224975420044377093840129033768637156916559105403410621096474201167952190222061304991679031696817866845254772385103";

		q = "168948979446568549128904872359202136889988758063389262498988342580702469937826651790256027874811507382237501956442022725171767245391157370751435469567304073526554415932826314524753550380801279222674314583726076156018428627498219458277467205217655415884184878450088019895339673518002768519032287295752509057013";

		LInt n, phi;

		n = p*q;
		LInt one;

		one = 1;

		LInt t1 = q - one;

		phi = (p - one)*t1;


		LInt d = 3;

		MInt dmod = MInt(n, d);
		MInt emod = IntTools<BIT_SIZE>::GetInverse(dmod);

		LInt e = emod;



		publicKey.d = d;
		publicKey.n = n;

		privateKey.p = p;
		privateKey.q = q;
	}


	{
		FileInputStream o(fileName);

		FileOutputStream e(L"J:\\t1_enc.txt");

		RSAEncryptionConverter<BIT_SIZE> c(r);

		c.SetParameters(publicKey);

		c(o, e);
	}

	{
		FileInputStream e(L"J:\\t1_enc.txt");

		FileOutputStream d(L"J:\\t1_dec.txt");

		RSADecryptionConverter<BIT_SIZE> c;

		c.SetParameters(publicKey, privateKey);

		c(e, d);
	}
	return false;
}
