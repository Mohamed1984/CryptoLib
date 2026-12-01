#include "stdafx.h"


#define _CRTDBG_MAP_ALLOC  
#include <stdlib.h>  

#ifdef _DEBUG  
	#ifndef DBG_NEW  
		#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )  
		#define new DBG_NEW  
	#endif  
#endif  // _DEBUG  

#include <crtdbg.h>  


#include <iostream>
#include "TestLongInteger.h"
#include "TestModInteger.h"
#include "TestIntTools.h"
#include "TestPrimeGenerator.h"
//#include "TestEncryption.h"
//#include "TestMontgomery.h"
//#include "TestSHA3.h"
//#include "TestSHA1_160.h"
#include "TestEncryptionDecryption.h"
//#include "SignerVerifier.h"
//#include "TestAES.h"
//#include "TestBlockCipher.h"

//#include "TestSimpleRNG.h"
//#include "TestFortuna.h"
//#include "TestLoadCertificate.h"
//#include "TestPermutationGenerator.h"
//#include "TestCombinationGenerator.h"
//
#include "TestAESFilter.h"

//#include "TestRSAConverter.h"

//#include "TestPasswordOrganizer.h"

//#include "TestSecureSystem.h"

#include "TestX509.h"

#include "CopyKey.h"

#include "TestKeyExport.h"

using namespace std;


int main(int argc, char*argv[])
{
	
	//TestLongInteger t;
	//t.Test();
	//TestModInteger t2;
	//t2.Test();

	//TestIntTools testIntTools;
	//testIntTools.Test();

	//TestPrimeGenerator testPGen;

	//testPGen.Test();


	//TestMontgomery testMon;
	//testMon.Test();

	//TestEncryption tec;
	//tec.Test();
	//TestSHA3 testSHA3;
	//testSHA3.Test();

	//TestSHA1_160 testSHA1;
	//testSHA1.Test();


	//TestRSAConverter testRSA;
	//testRSA.Test();

	//TestEncryptionDecryption testEncDec;
	//testEncDec.Test();

	//SignerVerifier svTest;
	//svTest.Test();

	//TestAES tAES;

	//tAES.Test();

	//TestBlockCipher testBlock;
	//testBlock.Test();

	//TestSimpleRNG rng;

	//rng.Test();

	//TestFortuna f;

	//f.Test();
	//TestLoadCertificate testLCRT;
	//testLCRT.Test();

	//TestPermutationGenerator pgen;
	//pgen.Test();

	//TestCombinationGenerator ggen;
	//ggen.Test();

	TestAESFilter testAESFilter;
	testAESFilter.Test();

	//TestRSAConverter testRSAConverter;
	//testRSAConverter.Test();

	//TestPasswordOrganizer testPasswordOrganizer;
	//testPasswordOrganizer.Test();

	//TestSecureSystem testSecureSystem;
	//testSecureSystem.Test();

	//_CrtDumpMemoryLeaks();

	//TestX509 testX509;
	//testX509.Test();

	//CopyKey cKey;
	//cKey.Test();

	//TestKeyExport exportKey;
	//exportKey.Test();
}