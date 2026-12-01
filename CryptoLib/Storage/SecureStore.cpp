#include "SecureStore.h"

#include "../DynamicMemoryStream.h" 
#include "../LongInteger.h"
#include "../ModInteger.h"
#include "../Tools.h"
#include <functional>
#include <ctime>
#include <codecvt>

namespace Amaan {
	const uint64_t SecureStore::uniqueIdentifier = 0xda2b7c5219642106;

	SecureStore::SecureStore()
	{
		serialNumberGenerator = 0;
	}


	SecureStore::~SecureStore()
	{
	}

	void SecureStore::AddSymmetricKey(const SymmetricKey& key)
	{
		if (symmetricKeys.find(key) == symmetricKeys.end())
			symmetricKeys.insert(key);
		else
			throw StoreItemAlreadyExistsException(u8"هناك مفتاح مفرد بنفس العنوان في المستودع");
	}

	void SecureStore::AddASymmetricKey(const ASymmetricKey& key)
	{
		if (asymmetricKeys.find(key) == asymmetricKeys.end())
			asymmetricKeys.insert(key);
		else
			throw StoreItemAlreadyExistsException(u8"هناك مفتاح ثنائي بنفس العنوان في المستودع");
	}

	void SecureStore::AddCertificate(const Certificate& cert)
	{
		StoreCertificate scert(cert);
		if (certificateList.find(scert) == certificateList.end())
		{
			//check if there is other certificate with the same public key
			for (auto& c : certificateList)
			{
				if(c.TheCertificate.getOwnerPublicKey().n==
					cert.getOwnerPublicKey().n)
					throw StoreItemAlreadyExistsException(u8"هناك شهادة في المستودع بالفعل لهذا المفتاح الثنائي");
			}

			//check certificate consistency
			if (cert.VerifyMe() == false)
				throw FormatException(u8"التوقيع الرقمي على الشهادة غير صالح ");
			certificateList.insert(cert);
		}
		else
			throw StoreItemAlreadyExistsException(u8"هناك شهادة في المستودع بالفعل تحمل نفس التوقيع");
	}

	const std::set<SymmetricKey>& SecureStore::GetAllSymmetricKeys() const
	{
		return symmetricKeys;

	}

	const std::set<ASymmetricKey>& SecureStore::GetAllASymmetricKeys() const
	{
		return asymmetricKeys;
	}

	const std::set<StoreCertificate>& SecureStore::GetAllCertificates() const
	{
		return certificateList;
	}


	void SecureStore::RemoveSymmetricKey(const SymmetricKey & key)
	{
		symmetricKeys.erase(key);
	}

	void SecureStore::RemoveASymmetricKey(const ASymmetricKey & key)
	{
		asymmetricKeys.erase(key);
	}

	void SecureStore::RemoveCertificate(const Certificate & cert)
	{
		StoreCertificate scert(cert);
		certificateList.erase(scert);
	}

	std::set<ASymmetricKey>::const_iterator SecureStore::FindASymmetricKey(const std::vector<uint32_t>& publicKey) const
	{
		auto it = asymmetricKeys.begin();
		while (it != asymmetricKeys.end())
		{
			if (it->getN() == publicKey)
				break;
			it++;
		}
		return it;
	}

	std::vector<Certificate> SecureStore::FindCertificate(std::string OwnerTitle) const
	{
		std::vector<Certificate> certList;
		for (auto& cert : certificateList)
		{
			if (cert.TheCertificate.getOwnerTitle() == OwnerTitle)
			{
				certList.push_back(cert.TheCertificate);
			}
		}
		return certList;
	}

	std::set<StoreCertificate>::const_iterator SecureStore::FindCertificate(const CertificateSignature & Signature) const
	{
		auto it = certificateList.begin();
		while (it != certificateList.end())
		{
			if (it->TheCertificate.getSignature() == Signature)
				break;
			it++;
		}
		return it;
	}

	std::vector<Certificate> SecureStore::GetCertificateByIssuer(const PublicKeyInfo& IssuerPublicKey) const
	{
		std::vector<Certificate> certList;

		for (auto& cert : certificateList)
		{
			if (cert.TheCertificate.getIssuerPublicKey().n== IssuerPublicKey.n)
			{
				certList.push_back(cert.TheCertificate);
			}
		}
		return certList;
	}

	void SecureStore::MakeCertificateTrusted(const Certificate & cert, bool makeTrusted)
	{
		if(cert.IsSelfSigned()==false)
			throw StoreException(u8"يمكن جعل الشهادات الموقعة ذاتيا فقط موثوقة");

		StoreCertificate scert(cert);
		
		auto it = certificateList.find(scert);

		if (it == certificateList.end())
			throw StoreException(u8"الشهادة المطلوب جعلها موثوقة غير موجودة");

		StoreCertificate modifiedCert(it->TheCertificate);

		certificateList.erase(it);

		modifiedCert.IsTrusted = makeTrusted;

		certificateList.insert(modifiedCert);
	}

	bool SecureStore::IsCertificateTrusted(const Certificate& cert) const
	{
		StoreCertificate scert(cert);
		auto it = certificateList.find(scert);
		if (it == certificateList.end())
			throw StoreException(u8"الشهادة المطلوب جعلها موثوقة غير موجودة");
		return it->IsTrusted;
	}

	LongInteger<128> SecureStore::GetSerialNumber()
	{
		serialNumberGenerator = serialNumberGenerator + 1;
		return serialNumberGenerator;
	}

	
	bool SecureStore::VerifyCertificateTrustedRoot(const Certificate& c) const
	{
		Certificate cert = c;

		bool success = false;

		std::set<Certificate> visitedCertificates;

		do
		{
			//verify signature is correct
			success = cert.VerifyMe();
			if (success == false)
				return false;

			//check if the certificate is trusted
			success = IsCertificateTrusted(cert);
			if (success == true)
				return true;

			//add to visitedCertificates (to avoid visiting it again)
			visitedCertificates.insert(cert);
			//get Issuer
			success = FindIssuerOfCertificate(cert, cert);
			if (success == false)
				return false;

			//Is visited before?
			if (visitedCertificates.find(cert) != visitedCertificates.end())
				return false;
		} while (true);

		return success;
	}

	bool SecureStore::FindIssuerOfCertificate(const Certificate & thisCert, Certificate & result) const
	{
		for (auto& e : certificateList)
		{
			if (e.TheCertificate.getOwnerPublicKey().n ==
				thisCert.getIssuerPublicKey().n)
			{
				result = e.TheCertificate;
				return true;
			}
		}
		return false;
	}

	

	std::vector<Certificate> SecureStore::GetCertificateChain(const Certificate & c)
	{
		Certificate cert = c;

		bool success = false;

		std::set<Certificate>  visitedCertificates;

		std::vector<Certificate> result;
		do
		{
			//add to visitedCertificates (to avoid visiting it again)
			visitedCertificates.insert(cert);

			result.push_back(cert);

			//verify signature is correct
			success = cert.VerifyMe();

			if (success == false)
				break;

			//check if the certificate is trusted
			success = IsCertificateTrusted(cert);
			if (success == true)
				break;


			//get Issuer
			success = FindIssuerOfCertificate(cert, cert);
			if (success == false)
				break;

			//Is visited before?
			if (visitedCertificates.find(cert) != visitedCertificates.end())
				break;
		} while (true);


		return result;
	}

	InputStream & operator >> (InputStream & in, SecureStore & store)
	{
		//read unique identifier
		uint64_t uniqueIdentifier;
		in >> uniqueIdentifier;
		if (store.uniqueIdentifier != uniqueIdentifier)
			throw StoreException(u8"ملف المستودع تالف");

		//read sequence number generator
		in >> store.serialNumberGenerator;

		//read symmetric keys
		uint32_t size;
		in >> size;
		for (int i = 0; i < size; i++)
		{
			SymmetricKey key = SymmetricKey::Deserialize(in);
			store.symmetricKeys.insert(key);
		}


		//read asymmetric keys
		in >> size;
		for (int i = 0; i < size; i++)
		{
			ASymmetricKey key = ASymmetricKey::Deserialize(in);
			store.asymmetricKeys.insert(key);
		}

		//read certificate list
		in >> size;
		for (int i = 0; i < size; i++)
		{
			Certificate cert = Certificate::Deserialize(in);
			StoreCertificate scert(cert);
			in >> scert.IsTrusted;
			store.certificateList.insert(scert);
		}

		return in;
	}

	OutputStream & operator<<(OutputStream & out, SecureStore & store)
	{

		//write unique identifier
		out << store.uniqueIdentifier;
		//write sequence number generator
		out << store.serialNumberGenerator;

		//write symmetric keys
		uint32_t size = store.symmetricKeys.size();
		out << size;
		for (auto& e : store.symmetricKeys)
		{
			out << e;
		}

		//write asymmetric keys
		size = store.asymmetricKeys.size();
		out << size;
		for (auto& e : store.asymmetricKeys)
		{
			out << e;
		}

		//write certificate list
		size = store.certificateList.size();
		out << size;
		for (auto& e : store.certificateList)
		{
			out << e.TheCertificate;
			out << e.IsTrusted;
		}
		return out;
	}



	

	//return number of written bytes
	//time is the number of seconds since 1/1/2000 00:00:00 UTC
	//writes UTCTime (years 1950-2049) or GeneralizedTime (other years) as required by X.509
	int writeTime(uint64_t time, uint8_t* buffer)
	{
		//exact offset from 1/1/1970 to 1/1/2000 (10957 days)
		const time_t secondsFrom1970To2000 = 946684800;

		time_t t = (time_t)time + secondsFrom1970To2000;

		tm ts;

		if (gmtime_s(&ts, &t) != 0)
			throw FormatException(u8"تاريخ الشهادة غير سليم");

		int fullYear = ts.tm_year + 1900;

		int month = ts.tm_mon + 1;

		int day = ts.tm_mday;

		int hour = ts.tm_hour;

		int minute = ts.tm_min;

		int second = ts.tm_sec;

		int pos;
		if (fullYear >= 1950 && fullYear <= 2049)
		{
			buffer[0] = 0x17;//UTCTime
			buffer[1] = 13;
			int year = fullYear % 100;
			buffer[2] = year / 10 + '0';
			buffer[3] = year % 10 + '0';
			pos = 4;
		}
		else
		{
			buffer[0] = 0x18;//GeneralizedTime
			buffer[1] = 15;
			buffer[2] = (fullYear / 1000) % 10 + '0';
			buffer[3] = (fullYear / 100) % 10 + '0';
			buffer[4] = (fullYear / 10) % 10 + '0';
			buffer[5] = fullYear % 10 + '0';
			pos = 6;
		}

		buffer[pos++] = month / 10 + '0';
		buffer[pos++] = month % 10 + '0';

		buffer[pos++] = day / 10 + '0';
		buffer[pos++] = day % 10 + '0';

		buffer[pos++] = hour / 10 + '0';
		buffer[pos++] = hour % 10 + '0';

		buffer[pos++] = minute / 10 + '0';
		buffer[pos++] = minute % 10 + '0';

		buffer[pos++] = second / 10 + '0';
		buffer[pos++] = second % 10 + '0';
		buffer[pos++] = 'Z';

		return pos;
	}

	//DER length encoding (shortest form)
	void encodeLength(OutputStream& out, int length)
	{
		if (length < 0)
			throw FormatException(u8"طول البيانات غير سليم");
		if (length <= 127)
		{
			uint8_t data = (uint8_t)length;
			out.Write(&data, 1);
		}
		else if (length <= 0xff)
		{
			uint8_t data[] = { 0x81, (uint8_t)length };
			out.Write(data, 2);
		}
		else if (length <= 0xffff)
		{
			uint8_t data[] = { 0x82, (uint8_t)(length >> 8), (uint8_t)(length & 0xff) };
			out.Write(data, 3);
		}
		else if (length <= 0xffffff)
		{
			uint8_t data[] = { 0x83, (uint8_t)(length >> 16), (uint8_t)((length >> 8) & 0xff), (uint8_t)(length & 0xff) };
			out.Write(data, 4);
		}
		else
		{
			uint8_t data[] = { 0x84, (uint8_t)(length >> 24), (uint8_t)((length >> 16) & 0xff), (uint8_t)((length >> 8) & 0xff), (uint8_t)(length & 0xff) };
			out.Write(data, 5);
		}
	}

	void encodeTag(OutputStream& out, int tagNumber, DynamicMemoryStream& content)
	{
		uint8_t tag = tagNumber;
		out.Write(&tag, 1);
		int length = content.GetSize();
		encodeLength(out, length);
		out << content;
	}

	//wraps the content to be contained in the tag specified bt tag number  
	void EmbedInTag(DynamicMemoryStream& content, int tagNumber)
	{
		DynamicMemoryStream temp;
		content.Seek(0);
		encodeTag(temp, tagNumber, content);
		content.Seek(0);
		temp.Seek(0);
		content << temp;
	}

	int writeName(OutputStream& out, std::vector<std::string> str)
	{
		DynamicMemoryStream commonNameSet;
		for (int i = 0; i < str.size(); i++)
		{
			std::string s = str[i];

			int len = s.length();
			//CHECK 12 decimal or not
			DynamicMemoryStream utf8, attrVal, attr;

			//write UTF8 string
			for (int i = 0; i < s.length(); i++)
			{
				uint8_t ch = s[i];
				utf8.Write(&ch, 1);
			}
			utf8.Seek(0);
			//write the UTF8 string with tag
			encodeTag(attrVal, 12, utf8);

			//write AttributeTypeAndValue
			uint8_t attrType[] = { 0x06,0x03,0x55, 0x04,0x03 };
			attr.Write(attrType, 5);
			attrVal.Seek(0);
			attr << attrVal;

			attr.Seek(0);
			DynamicMemoryStream attrValSeq;
			encodeTag(attrValSeq, 0x30, attr);
			attrValSeq.Seek(0);

			commonNameSet << attrValSeq;
		}
		commonNameSet.Seek(0);
		DynamicMemoryStream commonNames;
		encodeTag(commonNames, 0x31, commonNameSet);
		commonNames.Seek(0);
		DynamicMemoryStream outData;

		encodeTag(outData, 0x30, commonNames);

		int size = outData.GetSize();

		outData.Seek(0);

		out << outData;

		return size;
	}

	int getNonZeroLength(uint8_t*data, int size)
	{
		int zeroPadding = 0;
		while (zeroPadding < size && data[zeroPadding] == 0)
			zeroPadding++;
		for (int i = 0; i < size - zeroPadding; i++)
			data[i] = data[i + zeroPadding];
		return size - zeroPadding;
	}


	void encodeIntData(OutputStream& out, uint8_t * data, int dataLen)
	{
		uint8_t byte = 0x2;
		out << byte;

		int nonzeroLen = getNonZeroLength(data, dataLen);

		if (nonzeroLen == 0)//the value zero is encoded as a single zero byte
		{
			encodeLength(out, 1);
			byte = 0;
			out << byte;
			return;
		}

		if (data[0] & 0x80)
		{
			encodeLength(out, nonzeroLen + 1);
			byte = 0;
			out << byte;
		}
		else
		{
			encodeLength(out, nonzeroLen);
		}
		out.Write(data, nonzeroLen);
	}

	
	
	template <int BitCount>
	void serializeStandardCertificate(const Certificate& cert, OutputStream & out, RNG& rng,SecureStore& store)
	{
		typedef LongInteger<BitCount> LInt;
		typedef ModInteger<BitCount> MInt;

		StoreCertificate scert(cert);
		auto certList = store.GetAllCertificates();
		if (certList.find(scert)==certList.end())
			throw SecurityException(u8"لم يتم العثور على الشهادة في مستودع الأسرار ");

		auto it = store.FindASymmetricKey(cert.getIssuerPublicKey().n);
		if(it==store.GetAllASymmetricKeys().end())
			throw SecurityException(u8"المفتاح الثنائي لضامن الشهادة غير موجود");

		ASymmetricKey issuerKey = *it;

		DynamicMemoryStream tbs;

		//version
		uint8_t ver_bytes[] = { 0xa0,3,2,1,2 };
		tbs.Write(ver_bytes, 5);

		//serial number
		
		uint8_t serialNumber[Certificate::SerialNumberBitSize / 8];
		cert.getSerialNumber().ToByteArray(serialNumber, false);
		encodeIntData(tbs, serialNumber, Certificate::SerialNumberBitSize / 8);
		
		//algorithm 06 09 2A 86 48 86 F7  0D 01 01 05 05 00
		// 0x06, 0x09, 0x60, 0x86, 0x48, 0x01, 0x65, 0x03, 0x04, 0x02, 0x0A
		uint8_t algorithmId[] = { 0x30,0xd,0x06, 0x09, 0x60, 0x86, 0x48, 0x01, 0x65, 0x03, 0x04, 0x02, 0x03,0x05,0x00 };
		tbs.Write(algorithmId, sizeof algorithmId);

		//issuer
		std::vector<std::string> issuerName{u8"غير معروف"};
		
		
		{
			//search for issuer certificate
			for (auto it = certList.begin();
				it != certList.end(); it++)
			{
				auto& c = it->TheCertificate;
				if (c.getOwnerPublicKey().n == cert.getIssuerPublicKey().n)
				{
					issuerName[0] = c.getOwnerTitle();
					break;
				}
			}
		}
		writeName(tbs, issuerName);

		//validity
		{
			DynamicMemoryStream validity;
			uint8_t timeBuffer[32];
			int writtenBytes = writeTime(cert.getFromTime(), timeBuffer);

			validity.Write(timeBuffer, writtenBytes);

			writtenBytes = writeTime(cert.getToTime(), timeBuffer);

			validity.Write(timeBuffer, writtenBytes);

			validity.Seek(0);

			encodeTag(tbs, 0x30, validity);
		}
		//subject
		std::vector<std::string> subjects{ cert.getOwnerTitle() // , cert.getOwnerDetails()
	};

		writeName(tbs, subjects);

		std::string a;
		//SubjectPublickKeyInfo
		DynamicMemoryStream keyString;
		
		{
			//sequence of public key (n,d)
			//uint8_t data = 0x30;
			//keyString << data;

			LInt n (cert.getOwnerPublicKey().n);//n (chunks of 32-bit size)
			LInt d(cert.getOwnerPublicKey().d);

			//encodeLength(keyString, n.size()*4+1 + 4 + d.size()*4+1 + 4);

			//encode n
			uint8_t data_bytes[BitCount / 8];
			n.ToByteArray(data_bytes, false);
			encodeIntData(keyString, data_bytes, BitCount / 8);
			//encode d
			d.ToByteArray(data_bytes, false);
			encodeIntData(keyString, data_bytes, BitCount / 8);

			EmbedInTag(keyString, 0x30);
			////encode n
			//data = 0x2;
			//keyString << data;
			//
			//encodeLength(keyString, n.size() * 4+1);
			////leading 0 of integer
			//data = 0;
			//keyString << data;
			////don't write leading zeros
			//for (auto it=n.rbegin();
			//	it!=n.rend();it++)
			//{
			//	auto e = *it;
			//	
			//	uint8_t data = e >> 24;
			//	keyString.Write(&data, 1);

			//	data = (e >> 16) & 0xff;
			//	keyString.Write(&data, 1);

			//	data = (e >> 8) & 0xff;
			//	keyString.Write(&data, 1);

			//	data = e & 0xff;
			//	keyString.Write(&data, 1);
			//}

			//encode d
			//encodeIntData(keyString, d.data(), d.size());
			//data = 0x2;
			//keyString << data;
			//encodeLength(keyString, d.size() * 4+1);
			////leading 0 of integer
			//data = 0;
			//keyString << data;
			//bool zeroLead = true;
			//for (auto it = d.rbegin();
			//	it != d.rend(); it++)
			//{
			//	auto e = *it;

			//	if (e == 0 && zeroLead)
			//		continue;
			//	zeroLead = false;

			//	uint8_t data = e >> 24;
			//	keyString.Write(&data, 1);

			//	data = (e >> 16) & 0xff;
			//	keyString.Write(&data, 1);

			//	data = (e >> 8) & 0xff;
			//	keyString.Write(&data, 1);

			//	data = e & 0xff;
			//	keyString.Write(&data, 1);
			//}
			keyString.Seek(0);
		}
		DynamicMemoryStream key;

		uint8_t padding = 0;
		key.Write(&padding, 1);
		key << keyString;
		EmbedInTag(key, 0x3);
		key.Seek(0);

		DynamicMemoryStream subjectAlgKey;
		uint8_t signAlgId[] = { 0x30,0xd,0x06,0x09,0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x01,0x01,0x05,0x00 };
		subjectAlgKey.Write(signAlgId, sizeof(signAlgId));
		subjectAlgKey << key;
		subjectAlgKey.Seek(0);


		DynamicMemoryStream subjectKeyInfo;
		encodeTag(subjectKeyInfo, 0x30, subjectAlgKey);
		subjectKeyInfo.Seek(0);

		tbs << subjectKeyInfo;

		//add issuer unique identifier (use the public key reversed)
		{
			auto issuerN = cert.getIssuerPublicKey().n;
			DynamicMemoryStream nString;
			uint8_t data = 0x00;
			nString << data;
			for (auto it = issuerN.rbegin();
				it != issuerN.rend(); it++)
			{
				auto e = *it;

				uint8_t data = e >> 24;
				nString.Write(&data, 1);

				data = (e >> 16) & 0xff;
				nString.Write(&data, 1);

				data = (e >> 8) & 0xff;
				nString.Write(&data, 1);

				data = e & 0xff;
				nString.Write(&data, 1);
			}
			nString.Seek(0);
			//issuerUniqueID [1] IMPLICIT BIT STRING
			encodeTag(tbs, 0x81, nString);

		}

		//add owner unique identifier (use the public key reversed)
		{
			auto ownerN = cert.getOwnerPublicKey().n;
			DynamicMemoryStream nString;
			uint8_t data = 0x00;
			nString << data;

			for (auto it = ownerN.rbegin();
				it != ownerN.rend(); it++)
			{
				auto e = *it;

				uint8_t data = e >> 24;
				nString.Write(&data, 1);

				data = (e >> 16) & 0xff;
				nString.Write(&data, 1);

				data = (e >> 8) & 0xff;
				nString.Write(&data, 1);

				data = e & 0xff;
				nString.Write(&data, 1);
			}
			nString.Seek(0);
			//subjectUniqueID [2] IMPLICIT BIT STRING
			encodeTag(tbs, 0x82, nString);

		}
		tbs.Seek(0);

		//generate signature
		DynamicMemoryStream signResult;
		{
			auto& signer = issuerKey.GetSignerFromKey(rng);
			signer(tbs, signResult);
			tbs.Seek(0);
			signResult.Seek(0);

			std::vector<uint8_t> signResultReverse;

			while (signResult.EOS() == false)
			{
				uint8_t data;
				signResult >> data;
				signResultReverse.push_back(data);
			}

			//reverse the byte order
			signResult.Reset();

			for (auto it = signResultReverse.rbegin(); it != signResultReverse.rend(); it++)
			{
				signResult << (*it);
			}

			signResult.Seek(0);
			delete &signer;
		}

		DynamicMemoryStream certBody;

		encodeTag(certBody, 0x30, tbs);

		certBody.Write(algorithmId, sizeof algorithmId);

		{
			DynamicMemoryStream sigString;
			uint8_t padding = 0;
			sigString.Write(&padding, 1);
			sigString << signResult;
			
			sigString.Seek(0);
			DynamicMemoryStream sig;
			encodeTag(sig, 0x3, sigString);
			sig.Seek(0);

			certBody << sig;
			certBody.Seek(0);
		}
		DynamicMemoryStream certAll;
		encodeTag(certAll, 0x30, certBody);
		certAll.Seek(0);
		out << "-----BEGIN CERTIFICATE-----\n";
		Tools::Base64Encode(certAll, out);
		out << "\n-----END CERTIFICATE-----\n";
	}

	void SecureStore::SerializeStandardCertificate(const Certificate& cert, OutputStream & out, RNG& rng)
	{
		switch (cert.getOwnerPublicKey().n.size() * 32)
		{
		case 1024:
			serializeStandardCertificate<1024>(cert, out, rng,*this);
			break;
		case 2048:
			serializeStandardCertificate<2048>(cert, out, rng, *this);
			break;
		case 3072:
			serializeStandardCertificate<3072>(cert, out, rng, *this);
			break;
		case 4096:
			serializeStandardCertificate<4096>(cert, out, rng, *this);
			break;
		default:
			throw StoreException(u8"حجم المفتاح خاطئ");
		}
	}

	
	template <int BitCount> void serializeStandardASymmetricKey(const ASymmetricKey & key, OutputStream & out, RNG & rng)
	{
		typedef LongInteger<BitCount> LInt;
		typedef ModInteger<BitCount> MInt;
		//calculate asymmetric key parameters
		LInt  p(key.getP());

		LInt  q(key.getQ());

		LInt e(key.getD());

		LInt n = p*q;

		LInt one = 1;

		LInt phi;

		LInt t1 = p - one;

		LInt t2 = q - one;

		phi = t2*t1;

		MInt emod(phi, e);
		MInt dmod(phi, one);

		dmod = IntTools<BitCount>::GetInverse(emod);


		LInt d = dmod;

		MInt DPmod(t1, d);

		LInt DP = DPmod;

		MInt DQmod(t2, d);

		LInt DQ = DQmod;

		MInt qmodp(p, q);

		MInt InverseQmod(p, one);

		InverseQmod = IntTools<BitCount>::GetInverse(qmodp);

		//auto r1 = qmodp*InverseQmod;

		LInt InverseQ = InverseQmod;

		DynamicMemoryStream keyStream;

		bool littleEndian=false;
		
		//version
		{
			uint8_t ver[] = { 0x2,1,0 };
			keyStream.Write(ver, sizeof(ver));
		}
		//modulus
		{
			//add n bytes
			uint8_t data[BitCount / 8];
			n.ToByteArray(data, littleEndian);
			encodeIntData(keyStream,data, BitCount / 8);
		}

		//e
		{
			//add e bytes
			uint8_t data[BitCount / 8];
			e.ToByteArray(data, littleEndian);
			encodeIntData(keyStream, data, BitCount / 8);
		}

		//d
		{
			//add d bytes
			uint8_t data[BitCount / 8];
			d.ToByteArray(data, littleEndian);
			encodeIntData(keyStream, data, BitCount / 8);
		}

		//p
		{
			//add p bytes
			uint8_t data[BitCount / 8];
			p.ToByteArray(data, littleEndian);
			encodeIntData(keyStream, data, BitCount / 8);
		}

		//q
		{
			//add q bytes
			uint8_t data[BitCount / 8];
			q.ToByteArray(data, littleEndian);
			encodeIntData(keyStream, data, BitCount / 8);
		}

		//Dp
		{
			//add DP bytes
			uint8_t data[BitCount / 8];
			DP.ToByteArray(data, littleEndian);
			encodeIntData(keyStream, data, BitCount / 8);
		}

		//DQ
		{
			//add DQ bytes
			uint8_t data[BitCount / 8];
			DQ.ToByteArray(data, littleEndian);
			encodeIntData(keyStream, data, BitCount / 8);
		}

		//InverseQ
		{
			//add InverseQ bytes
			uint8_t data[BitCount / 8];
			InverseQ.ToByteArray(data, littleEndian);
			encodeIntData(keyStream, data, BitCount / 8);
		}
		keyStream.Seek(0);
		DynamicMemoryStream result;
		//add header
		encodeTag(result, 0x30, keyStream);
		result.Seek(0);
		//encode asymmetric key
		//DynamicMemoryStream oneKey;
		//{
		//	//sequence,version,algorithm oid
		//	uint8_t data = 0x30;
		//	oneKey << data;
		//	encodeLength(oneKey, 18+4+keyStream.GetSize());
		//	uint8_t header[] = { /*version*/0x02,1,0,
		//	/*algorithm*/0x30,0x0d,0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x01,0x05,0x00,
		//	0x04};
		//	oneKey.Write(header, sizeof(header));
		//	encodeLength(oneKey, keyStream.GetSize());
		//	oneKey << keyStream;
		//	keyStream.Seek(0);
		//	oneKey.Seek(0);
		//}
		out << "-----BEGIN RSA PRIVATE KEY-----\n";
		//Base64 encode data
		Tools::Base64Encode(result, out);
		out << "\n-----END RSA PRIVATE KEY-----\n";
		//out << keyStream;// oneKey;
		/*auto& privateKeyInfo = oneKey;

		{
			DynamicMemoryStream safeBagSeq;
			uint8_t header[] = { 0x06, 0x0B, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x0C, 0x0A, 0x01, 0x01 };
			safeBagSeq.Write(header, sizeof header);

			encodeTag(safeBagSeq, 0xa0, privateKeyInfo);
			safeBagSeq.Seek(0);

			DynamicMemoryStream safeBag;
			encodeTag(safeBag, 0x30, safeBagSeq);
			safeBag.Seek(0);

			DynamicMemoryStream safeContents;
			encodeTag(safeContents, 0x30, safeBag);
			safeContents.Seek(0);

			DynamicMemoryStream contentInfo1;
			{
				DynamicMemoryStream contentInfo1Seq;
				uint8_t header[] = { 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x07, 0x01 };
				contentInfo1Seq.Write(header, sizeof header);
				encodeTag(contentInfo1Seq, 0x4, safeContents);
				contentInfo1Seq.Seek(0);
				encodeTag(contentInfo1, 0x30, contentInfo1Seq);
				contentInfo1.Seek(0);
			}

			DynamicMemoryStream authenticatedSafe;
			encodeTag(authenticatedSafe, 0x30, contentInfo1);
			authenticatedSafe.Seek(0);


			DynamicMemoryStream contentInfo2;
			{
				DynamicMemoryStream contentInfo2Seq;
				uint8_t header[] = { 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x07, 0x01 };
				contentInfo2Seq.Write(header, sizeof header);
				encodeTag(contentInfo2Seq, 0x4, authenticatedSafe);
				contentInfo2Seq.Seek(0);
				encodeTag(contentInfo2, 0x30, contentInfo2Seq);
				contentInfo2.Seek(0);
			}

			DynamicMemoryStream pfxSeq;
			{
				uint8_t ver[] = {0x2,1,3};
				pfxSeq.Write(ver, sizeof ver);
				pfxSeq << contentInfo2;
				pfxSeq.Seek(0);
			}

			DynamicMemoryStream pfx;
			encodeTag(pfx, 0x30, pfxSeq);
			pfx.Seek(0);

			out << pfx;

		}*/
		

		//auto 
		//out << oneKey;


		//keyStream.Seek(0);
		//out << keyStream;

		
		//DynamicMemoryStream pkg;
		//encodeTag(pkg, 0x30, oneKey);


	}
	void SecureStore::SerializeStandardASymmetricKey(const ASymmetricKey & key, OutputStream & out, RNG & rng)
	{
		switch (key.getN().size()*32)
		{
		case 1024:
			serializeStandardASymmetricKey<1024>(key, out, rng);
			break;
		case 2048:
			serializeStandardASymmetricKey<2048>(key, out, rng);
			break;
		case 3072:
			serializeStandardASymmetricKey<3072>(key, out, rng);
			break;
		case 4096:
			serializeStandardASymmetricKey<4096>(key, out, rng);
			break;
		default:
			throw StoreException(u8"حجم المفتاح خاطئ");
		}
	}
	
	/*
	int writeField(InputStream& in, OutputStream& value)
	{
	uint8_t tag, length;
	in >> tag;
	//if (tag != TAG_SEQ)
	//throw "Invalid tag";

	uint64_t trueLen = readLength(in);

	//read true length bytes and inject into tbs stream
	for (int i = 0; i < trueLen; i++)
	{
	uint8_t byte;
	in >> byte;
	value << byte;
	}
	return tag;
	}*/
	//uint64_t readLength(InputStream& in);
	//int parseField(InputStream& in, OutputStream& value);

	//InputStream& operator >> (InputStream& in, Certificate& cert)
	//{
	/*DynamicMemoryStream certContents;

	//uint8_t hh[1024];
	//in.Read(hh, 1024);

	int allSeq = parseField(in, certContents);
	if (allSeq != TAG_SEQ)
	throw "invalid tag";

	certContents.Seek(0);

	DynamicMemoryStream tbs,signatureAlgorithm,signatureValue;

	int tagTbs = parseField(certContents, tbs);
	if (tagTbs != TAG_SEQ)
	throw "invalid tag";

	//parse tbs
	{
	tbs.Seek(0);
	DynamicMemoryStream version, serialNumber, signature, issuer, validity,
	subject, subjectPublicKeyInfo;

	int tagVersion = parseField(tbs, version);
	if (tagVersion == 0xa0)//version optional field exists
	{
	version.Seek(0);
	DynamicMemoryStream ver;
	tagVersion = parseField(version, ver);
	if (tagVersion != TAG_INT)
	throw "invalid tag";
	}
	int tagSerialNumber = parseField(tbs, serialNumber);
	if (tagSerialNumber != TAG_INT)
	throw "invalid tag";
	int tagSignature = parseField(tbs, signature);
	if (tagSignature != TAG_SEQ)
	throw "invalid tag";
	int tagIssuer = parseField(tbs, issuer);
	if (tagIssuer != TAG_SEQ)
	throw "invalid tag";
	int tagValidity = parseField(tbs, validity);
	if (tagValidity != TAG_SEQ)
	throw "invalid tag";
	int tagSubject = parseField(tbs, subject);
	if (tagSubject != TAG_SEQ)
	throw "invalid tag";
	int tagSubjectPubicKeyInfo = parseField(tbs, subjectPublicKeyInfo);
	if (tagSubjectPubicKeyInfo != TAG_SEQ)
	throw "invalid tag";
	}

	int tagSignatureAlgorithm = parseField(certContents, signatureAlgorithm);
	if (tagSignatureAlgorithm != TAG_SEQ)
	throw "invalid tag";

	int tagSignatureValue = parseField(certContents, signatureValue);
	if (tagSignatureValue != TAG_BIT_STRING)
	throw "invalid tag";

	return in;*/
	//}
	/*uint64_t readLength(InputStream& in)
	{
	uint8_t length;
	in >> length;

	uint64_t trueLen = length;
	if ((trueLen & 0x80) != 0)//multibyte length field
	{
	trueLen = 0;
	length = length & ~(0x80);

	for (int i = 0; i < length; i++)
	{
	trueLen <<= 8;
	uint8_t byte;
	in >> byte;
	trueLen |= byte;
	}
	}

	return trueLen;
	}

	int parseField(InputStream& in, OutputStream& value)
	{
	uint8_t tag, length;
	in >> tag;
	//if (tag != TAG_SEQ)
	//throw "Invalid tag";

	uint64_t trueLen = readLength(in);

	//read true length bytes and inject into tbs stream
	for (int i = 0; i < trueLen; i++)
	{
	uint8_t byte;
	in >> byte;
	value << byte;
	}
	return tag;
	}*/
}