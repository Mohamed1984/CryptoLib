#include "SymmetricKey.h"
#include "../AES_256.h" 
#include "../AES_128.h"
#include "../basic.h"


namespace Amaan {

	SymmetricKey SymmetricKey::Empty;


	SymmetricKey::SymmetricKey()
	{
	}


	SymmetricKey::~SymmetricKey()
	{
		Title = "";
		Description = "";
		for (auto& e : Key)
			e = 0;
	}

	SymmetricKey SymmetricKey::GenerateNew(std::string title, std::string desc, RNG & rng, SymmetricKeyEnum keyType)
	{
		
		SymmetricKey key;

		key.Title = title;
		key.Description = desc;
		switch (keyType)
		{
		case AES_128_TYPE:
		{
			uint8_t keyBytes[128 / 8];
			rng.GenerateRandomBytes(keyBytes, 128 / 8);
			key.Key.resize(128 / 8);
			for (int i = 0; i < 128 / 8; i++)
			{
				key.Key[i] = keyBytes[i];
			}
		}
		break;
		case AES_256_TYPE:
		{
			uint8_t keyBytes[256 / 8];
			rng.GenerateRandomBytes(keyBytes, 256 / 8);
			key.Key.resize(256 / 8);
			for (int i = 0; i < 256 / 8; i++)
			{
				key.Key[i] = keyBytes[i];
			}
		}
		break; 
		default:
			throw IllegalVarietyException(u8"الحجم المطلوب للمفتاح المفرد غير معلوم");
		}
		return key;
	}

	AES& SymmetricKey::GetAESFromKey() const
	{
		if (Key.size() == 128 / 8)
		{
			auto aes = new AES_128();
			aes->SetKey(Key.data());
			return *aes;
		}
		else if (Key.size() == 256 / 8)
		{
			auto aes = new AES_256();
			aes->SetKey(Key.data());
			return *aes;
		}
		else
			throw SecurityException(u8"حجم المفتاح المفرد فير مناسب");
	}

	bool SymmetricKey::operator<(const SymmetricKey & other) const
	{
		return Key < other.Key;
	}

	std::string SymmetricKey::getTitle() const
	{
		return Title;
	}

	std::string SymmetricKey::getDescription() const
	{
		return Description;
	}

	std::vector<uint8_t> SymmetricKey::getKey() const
	{
		return Key;
	}

	SymmetricKey SymmetricKey::Deserialize(InputStream & in)
	{
		SymmetricKey key;
		in >> key;
		return key;
	}

	InputStream& operator >> (InputStream& in, SymmetricKey& key)
	{
		in >> key.Title;
		in >> key.Description;
		in >> key.Key;
		return in;
	}
	OutputStream& operator << (OutputStream& out, const SymmetricKey& key)
	{
		out << key.Title;
		out << key.Description;
		out << key.Key;
		return out;
	}
}