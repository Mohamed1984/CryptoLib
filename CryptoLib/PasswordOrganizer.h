#pragma once
#include <vector>
#include <string>
#include "InputStream.h"
#include "OutputStream.h"
#include "SHA3_256.h"

namespace Amaan {
	enum PasswordMode
	{
		Mode_0_From_0,
		Mode_1_From_1,
		Mode_2_From_2,
		Mode_2_From_3,
		Mode_3_From_4,
		Mode_3_From_5
	};

	using namespace std;

	class PasswordOrganizer
	{
	public:
		PasswordOrganizer(PasswordMode mode);
		virtual ~PasswordOrganizer();

		void ProvidePassword(std::string password, int index = 0);

		//get 256-bit password hash
		void GetPasswordHash(uint8_t data[]);

		//provide the password set used to access the system
		void SetupPasswords(std::vector<std::string> passwords, RNG& rng);

		void LoadPasswordHelpData(InputStream& in);

		void SavePasswordHelpData(OutputStream& out);

	protected:
		PasswordMode passwordMode;
		std::vector<std::string> passwordList;
		std::vector<bool> providedPasssword;

		//password masks (one 256-bit mask per password combination)
		std::vector<uint8_t> helpData;

	private:
		int getPasswodMaskIndex(std::vector<int> providedIndices);

		void addStringToHash(SHA3_256& hash, std::string str);

		int maskNum;
	};
}
