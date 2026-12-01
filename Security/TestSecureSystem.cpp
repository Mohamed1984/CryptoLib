#include "stdafx.h"
#include "TestSecureSystem.h"
#include <Storage\SecureStore.h>
#include <SecuritySystem.h>
#include <SimplePRNG.h>
#include <FileInputStream.h>
#include <FileOutputStream.h>
#include <PasswordOrganizer.h>


using namespace Amaan;

TestSecureSystem::TestSecureSystem()
{
}


TestSecureSystem::~TestSecureSystem()
{
}

bool TestSecureSystem::Test()
{
	SimplePRNG r;


	//SecuritySystem system;
	//SecureStore& store = system.GetStore();

	//Certificate cert1=system.CreateCertificate(u8"E1",u8"E1",u8"none",0,0, u8"ak2", r);

	
	

	//Certificate cert2=system.CreateCertificate(u8"E2", u8"E2", u8"none", 0, 0, u8"ak3", r);

	/*Certificate cert3;
	cert2.OwnerTitle = u8"E3";
	cert2.OwnerDetails = u8"E3";
	cert2.OwnerPublicKey.Algorithm = RSA1024;
	cert2.OwnerPublicKey.n.push_back(0);*/
	
	//store.AddCertificate(cert1);
	//store.AddCertificate(cert2);



	{
		SecuritySystem system;
		SecureStore& store = system.GetStore();
		//generate and add symmetric keys
		auto sk1 = SymmetricKey::GenerateNew(u8"SKey1", u8"SKey1", r, AES_256_TYPE);
		auto sk2 = SymmetricKey::GenerateNew(u8"SKey2", u8"SKey2", r, AES_256_TYPE);
		auto sk3 = SymmetricKey::GenerateNew(u8"SKey3", u8"SKey3", r, AES_256_TYPE);
		store.AddSymmetricKey(sk1);
		store.AddSymmetricKey(sk2);
		store.AddSymmetricKey(sk3);

		auto ak1 = ASymmetricKey::GenerateNew(u8"ak1", u8"ak1", r,RSA1024);
		
		auto ak2 = ASymmetricKey::GenerateNew(u8"ak2", u8"ak2", r, RSA1024);

		auto ak3 = ASymmetricKey::GenerateNew(u8"ak3", u8"ak3", r, RSA1024);

		store.AddASymmetricKey(ak1);
		store.AddASymmetricKey(ak2);
		store.AddASymmetricKey(ak3);

		
		
		Certificate cert1=system.CreateCertificate(u8"E1", u8"E1", u8"none", 0, 0, ak1, r);

		Certificate cert2=system.CreateCertificate(u8"E2", u8"E2", u8"none", 0, 0, ak2, r);

		Certificate cert3=system.CreateCertificate(u8"E3", u8"E3", u8"none", 0, 0, ak3, r);

		store.MakeCertificateTrusted(cert3,true);

	//save store
	
		FileOutputStream s(L"J:\\save.bin");
		PasswordOrganizer org(Mode_1_From_1);

		std::vector<string> passwords;
		passwords.push_back(u8"abcd");

		org.SetupPasswords(passwords, r);

		uint8_t passwordHash[256 / 8];

		org.ProvidePassword(passwords[0]);

		org.GetPasswordHash(passwordHash);

		system.SaveStore(s, passwordHash,r);
	}
	
	//load store
	{
		SecuritySystem system;

		FileInputStream s(L"J:\\save.bin");
		PasswordOrganizer org(Mode_1_From_1);

		org.LoadPasswordHelpData(s);

		org.ProvidePassword(u8"abcd");
		uint8_t passwordHash[256 / 8];

		org.GetPasswordHash(passwordHash);

		system.LoadStore(s, passwordHash);
	
		SecureStore& store = system.GetStore();

		//SymmetricKey rk1;
		//store.FindSymmetricKey(u8"SKey1", rk1);


		//ASymmetricKey ak1;
		//store.FindASymmetricKey(u8"ak1", ak1);

		//Certificate cert1;
		//cert1=store.FindCertificate(u8"E1")[0];

		//bool v = cert1.VerifyMe();

		//v = system.GetStore().VerifyCertificateTrustedRoot(cert1);
		int cc = 1;
	}
	return false;
}
