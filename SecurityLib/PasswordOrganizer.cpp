#include "PasswordOrganizer.h"
#include "AES_256.h"
#include "SHA3_256.h"
#include "CombinationGenerator.h"
#include <algorithm>

namespace Amaan {
	PasswordOrganizer::PasswordOrganizer(PasswordMode mode)
	{
		this->passwordMode = mode;

		maskNum = 0;
		switch (mode)
		{
		case Mode_1_From_1:
			passwordList.resize(1);
			providedPasssword.resize(1);
			maskNum = 0;
			break;
		case Mode_2_From_2:
			passwordList.resize(2);
			providedPasssword.resize(2);
			maskNum = 0;
			break;
		case Mode_2_From_3:
			passwordList.resize(3);
			providedPasssword.resize(3);
			maskNum = 3;
			break;
		case Mode_3_From_4:
			passwordList.resize(4);
			providedPasssword.resize(4);
			maskNum = 4;
			break;
		case Mode_3_From_5:
			passwordList.resize(5);
			providedPasssword.resize(5);
			maskNum = 5 * 4 / 2;
			break;
		}
		for (int i = 0; i < providedPasssword.size(); i++)
		{
			providedPasssword[i] = false;
		}
		//allocate storage for the password masks (empty when a single combination is used)
		helpData.assign((256 / 8)*maskNum, 0);
	}

	PasswordOrganizer::~PasswordOrganizer()
	{
		for (auto& e : helpData)
			e = 0;
		for (auto& p : passwordList)
			for (auto& ch : p)
				ch = 0;
	}

	void PasswordOrganizer::ProvidePassword(std::string password, int index)
	{
		if (index < 0 || index >= providedPasssword.size())
			throw LoginException(u8"رقم كلمة المرور غير سليم");
		passwordList[index] = password;
		providedPasssword[index] = true;
	}

	void PasswordOrganizer::GetPasswordHash(uint8_t data[])
	{
		//number of passwords the user supplied
		int passwordNum = 0;

		int minRequired = 0;
		switch (passwordMode)
		{
		case Mode_0_From_0:
			minRequired = 0;
			break;
		case Mode_1_From_1:
			minRequired = 1;
			break;
		case Mode_2_From_2:
			minRequired = 2;
			break;
		case Mode_2_From_3:
			minRequired = 2;
			break;
		case Mode_3_From_4:
			minRequired = 3;
			break;
		case Mode_3_From_5:
			minRequired = 3;
			break;
		}

		std::vector<int> providedPasswordIndices;

		SHA3_256 sha3;

		for (int i = 0; i < passwordList.size(); i++)
		{
			if (providedPasssword[i] == true)
			{
				std::string currentPassword = passwordList[i];

				addStringToHash(sha3, currentPassword);

				passwordNum++;
				providedPasswordIndices.push_back(i);

				if (passwordNum == minRequired)
					break;
			}
		}
		if (passwordNum < minRequired)
		{
			throw LoginException(u8"عدد كلمات المرور غير كافي");
		}
		sha3.EndData();

		//get hash from passwords
		uint8_t pHash[256 / 8];
		sha3.GetHashResult(pHash);

		//the output will depend on the mode
		switch (passwordMode)
		{
		case Mode_0_From_0:
		case Mode_1_From_1:
		case Mode_2_From_2:
			for (int i = 0; i < 256 / 8; i++)
			{
				data[i] = pHash[i];
			}
			break;
		case Mode_2_From_3:
		case Mode_3_From_4:
		case Mode_3_From_5:
		{
			int maskIndex = getPasswodMaskIndex(providedPasswordIndices);
			const uint8_t* mask = helpData.data() + maskIndex * 256 / 8;
			for (int i = 0; i < 256 / 8; i++)
			{
				data[i] = pHash[i] ^ mask[i];
			}
		}
		break;
		default:
			throw LoginException(u8"نمط دخول غير معلوم");
		}
		for (auto& e : pHash)
			e = 0;
	}

	void PasswordOrganizer::SetupPasswords(std::vector<std::string> passwords, RNG & rng)
	{

		//now we generate random password
		uint8_t password[256 / 8];
		rng.GenerateRandomBytes(password, 256 / 8);

		//now we calculate password hashes for all possible combinations

		int nn = 1, kk = 1;
		switch (passwordMode)
		{
		case Mode_0_From_0:
		case Mode_1_From_1:
		case Mode_2_From_2:
			//do nothing - no setup needed
			return;
		case Mode_2_From_3:
			nn = 3;
			kk = 2;
			break;
		case Mode_3_From_4:
			nn = 4;
			kk = 3;
			break;
		case Mode_3_From_5:
			nn = 5;
			kk = 3;
			break;
		default:
			assert(false);
		}
		if (passwords.size() != (size_t)nn)
			throw LoginException(u8"عدد كلمات المرور غير مناسب لنمط الدخول");

		CombinationGenerator cGen(nn, kk);


		SHA3_256 sha3;
		for (int i = 0; i < maskNum; i++)
		{

			sha3.Reset();

			//hash passwords of this permutation
			//auto perPasswords = getPasswordPermutationFromIndex(i);
			for (int j = 0; j < kk; j++)
			{
				auto passwordIndex = cGen[j];
				addStringToHash(sha3, passwords[passwordIndex]);
			}

			sha3.EndData();

			sha3.GetHashResult(helpData.data() + (256 / 8)*i);
			//xor the hash result with password
			for (int j = 0; j < 256 / 8; j++)
			{
				helpData[(256 / 8)*i + j] ^= password[j];
			}
			cGen.Next();
		}
		for (auto& e : password)
			e = 0;
	}

	void PasswordOrganizer::LoadPasswordHelpData(InputStream & in)
	{
		int size = (int)helpData.size();
		if (size == 0)
			return;
		if (in.Read(helpData.data(), size) != size)
			throw LoginException(u8"بيانات كلمات المرور غير مكتملة");
	}

	void PasswordOrganizer::SavePasswordHelpData(OutputStream & out)
	{
		int size = (int)helpData.size();
		if (size == 0)
			return;
		if (out.Write(helpData.data(), size) != size)
			throw StreamException(u8"حدث خطأ أثناء الكتابة إلى الوجهة");
	}


	void PasswordOrganizer::addStringToHash(SHA3_256& hash, std::string str)
	{
		for (auto& ch : str)
		{
			hash.WriteData((uint8_t*)&ch, sizeof(wchar_t));
		}
	}


	int PasswordOrganizer::getPasswodMaskIndex(std::vector<int> providedIndices)
	{
		std::sort(providedIndices.begin(), providedIndices.end());
		int nn = 1, kk = 1;
		switch (passwordMode)
		{
		case Mode_2_From_3:
			nn = 3;
			kk = 2;
			break;
		case Mode_3_From_4:
			nn = 4;
			kk = 3;
			break;
		case Mode_3_From_5:
			nn = 5;
			kk = 3;
			break;
		default:
			assert(false);
		}
		CombinationGenerator c(nn, kk);

		for (int i = 0; i < maskNum; i++)
		{
			int j;
			for (j = 0; j < kk; j++)
			{
				if (c[j] != providedIndices[j])
				{
					break;
				}
			}
			//match found;
			if (j == kk)
				return i;
			c.Next();
		}
		return 0;
	}
}