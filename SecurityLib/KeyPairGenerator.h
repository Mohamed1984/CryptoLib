#pragma once

#include "ModInteger.h"
#include "PrimeGenerator.h"
#include "IntTools.h"

namespace Amaan {
	template<int BitCount>
	struct PrivateKey
	{
		LongInteger<BitCount> p;
		LongInteger<BitCount> q;
	};

	template<int BitCount>
	struct PublicKey
	{
		LongInteger<BitCount> n;
		LongInteger<BitCount> d;
	};


	template<int BitCount>
	class KeyPairGenerator
	{
	public:
		typedef LongInteger<BitCount> LInt;
		KeyPairGenerator() {}
		virtual ~KeyPairGenerator() {}

		void GenerateKeys(RNG& ran, bool generateShortExponent)
		{

			int pLen = BitCount / 2;

			PrimeGenerator<BitCount> pGen;

			LInt p, q, n;

			do
			{
				p = pGen.Generate(ran, pLen);
				//p = "13901059689599287151";
				q = pGen.Generate(ran, pLen);
				//q = "17303323868972937893";

				//std::string pstr = (std::string)p;
				//std::string qstr = (std::string)q;

				n = p*q;

				if (n.GetBit(BitCount - 1) == 0x1)
					break;
			} while (true);

			LInt d;

			if (generateShortExponent)
			{
				d = 0x10001;
			}
			else {
				LInt p_1 = p - 1;
				LInt q_1 = q - 1;
				LInt phi_n = p_1*q_1;
				LInt gcd;
				LInt one = 1;
				do
				{
					d.GenerateRandomly(ran);

					d = d%phi_n;

					IntTools<BitCount>::CalcGCD(d, phi_n, gcd);
					if (gcd == one)
						break;
				} while (true);
			}
			//now we have p,q,d,e,n
			privateKey.p = p;
			privateKey.q = q;
			publicKey.d = d;
			publicKey.n = n;
		}
		PrivateKey<BitCount> GetPrivateKey()
		{
			return privateKey;
		}
		PublicKey<BitCount> GetPublicKey()
		{
			return publicKey;
		}
	private:
		PrivateKey<BitCount> privateKey;
		PublicKey<BitCount> publicKey;


	};

}