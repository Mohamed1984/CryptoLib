#include "stdafx.h"
#include "TestKeyExport.h"

#include <SecuritySystem.h>
#include <PasswordOrganizer.h>
#include <FileInputStream.h>
#include <FileOutputStream.h>
#include <DynamicMemoryStream.h>
#include <SimplePRNG.h>
#include <Tools.h>

using namespace Amaan;

TestKeyExport::TestKeyExport()
{
}


TestKeyExport::~TestKeyExport()
{
}

bool TestKeyExport::Test()
{
	
	PasswordOrganizer org(Mode_1_From_1);

	org.ProvidePassword(u8"123456");

	uint8_t hash[256 / 8];

	org.GetPasswordHash(hash);

	SecuritySystem system;

	FileInputStream f(LR"(J:\various\sign\store_owner.db)");


	system.LoadStore(f,hash);

	auto keyIt = system.GetStore().GetAllASymmetricKeys().begin();

	auto key = *keyIt;

	auto cert = *(system.GetStore().GetAllCertificates().begin());

	FileOutputStream out(LR"(J:\various\sign\owner.pem)");

	SimplePRNG rng;
	

	system.GetStore().SerializeStandardCertificate(cert.TheCertificate, out, rng);

	system.GetStore().SerializeStandardASymmetricKey(key, out, rng);

	return false;
}
