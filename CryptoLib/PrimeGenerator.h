#pragma once

#include "LongInteger.h"
#include "ModInteger.h"
#include "IntTools.h"
//#include <iostream>

namespace Amaan {
#define PRIMES_COUNT 428
	template<int BitCount>
	class PrimeGenerator
	{
	public:
		typedef LongInteger<BitCount> LInt;
		typedef ModInteger<BitCount>  MInt;
	public:

		PrimeGenerator()
		{
		}
		virtual ~PrimeGenerator()
		{

		}

		LInt Generate(RNG& ranGen, int bitSize, bool generateBigInt = true)
		{
			LInt x;
			int trial = 0;
			while (true)
			{
				trial++;
				x.GenerateRandomly(ranGen, bitSize);

				if (x.IsEven())
					continue;
				//only generate random integers > MAX_INT_VALUE/2 
				if (generateBigInt && x.GetBit(bitSize - 1) == 0x0)
				{
					continue;
				}

				if (basicPrimeTest(x) == false)//try basic prime test
					continue;


				//std::cout << "trial " << trial << std::endl;


				//std::cout << "number=" << (std::string)x << std::endl;
				//if (fermatTest(x) == false)
				//	continue;

				//std::cout << "Inside rabin" << std::endl;;
				bool rabinFailed = false;
				//try rabin test
				for (int i = 0; i < 64; i++)
				{
					if (RabinTest(x, testPrimes[i]) == false)
					{
						rabinFailed = true;
						break;
					}
				}
				if (rabinFailed == true)
					continue;

				//std::cout << std::endl << (std::string)x << std::endl;
				break;//all tests succeeded
			}
			//std::cout << "Generation success" << std::endl;;
			return x;
		}
	private:

		//divides the generated random number with pre-known primes
		bool basicPrimeTest(LInt& num)
		{
			//this number is the product of the first 400 prime numbers
			LongInteger<4096> commonPrimes{ 2874716410, 2728739501, 1869146280, 3419912253, 3642329043, 4217781973, 2546607436, 664179431, 2821688755, 1376695427, 194177965, 65121235, 81733271, 1415689992, 2920978072, 3968639618, 1305838, 1298925506, 483264910, 533742391, 3709218118,
				1643548446, 2151576409, 3929775557, 829032428, 3364144239, 2246103633, 3406170909, 1317214104, 2597646409, 2266984303, 581926564, 3921240613, 3226143086, 2119407933, 3432366891, 3581841445, 2242858117, 4219788501, 2839848372, 3484153542,
				3040311093, 566238389, 2681554255, 1172426484, 3646060468, 2534580507, 733485707, 2802284998, 2498305804, 1649759248, 3964098554, 1285995953, 557179477, 177568086, 958886742, 2177143656, 3169977298, 1040702679, 2474536027, 1357068094,
				3067109204, 1365948568, 759144375, 938365812, 3477326209, 2856131752, 2715957825, 383946909, 2390018689, 1808552175, 500937414, 3947556169, 2628576943, 3548462115, 3704577230, 2114617386, 3432304886, 1362707828, 814830588, 3442978836,
				151771051, 1444529551, 3068981182, 2329967149, 1539050933, 1922290007, 1732851604, 876759038, 2241164440, 2521234733, 991085028, 1292288774, 3969828736, 3750215914, 2559592088, 1670380930, 1682446359, 838090734, 3101646896, 3307064574,
				2643007114, 298793376, 692022456, 1880608936, 2037884688, 2218392966, 3382890314, 1108093656, 1789862480, 2346630140, 4034775189, 2256791102, 3755405791, 200546865, 1566955968, 677003997, 4064064292, 3571209901, 2555109829, 661545142,
				2708377648, 2132814280, 346641157, 3631092574, 477009884, 2519969003, 314839033 };

			if (BitCount > 4096)
			{
				LongInteger<BitCount> primes,d;
				primes = commonPrimes;
				IntTools<BitCount>::CalcGCD(primes, num, d);
				if (d == 1)
					return true;
				return false;
			}
			else//Bitcount <=4096
			{
				LongInteger<4096> numLong, d;
				numLong = num;
				IntTools<4096>::CalcGCD(commonPrimes, numLong, d);
				if (d == 1)
					return true;
				return false;
			}
			/*int n = PRIMES_COUNT;

			for (int i = 0; i < n; i++)
			{
				LInt q, r;

				LInt testPrime = testPrimes[i];

				num.FullDivision(testPrime, q, r);

				//if divisible by a basic prime, it is not prime
				if (r == 0)
					return false;
			}
			return true;*/
		}
		bool fermatTest(LInt& num)
		{
			LInt oneInt = 1;
			LInt x = 2;
			LInt p = num;
			LInt exponent = p - oneInt;


			IntTools<BitCount>::InitMontgomeryMul(p, data);

			LInt result = IntTools<BitCount>::MontPower(x, exponent, data);

			if (result == 1)
				return true;

			return false;
		}

		//Rabin primality test
		//we assume fermat test has already been done
		//bool RabinTest(LInt& num, uint32_t base)
		//{
		//	LInt& p = num;

		//	//decompose p-1 to 2^^s * q
		//	LInt q = num - 1;
		//	uint32_t s = 0;
		//	while (q.IsEven())
		//	{
		//		q = q / 2;
		//		s++;
		//	}

		//	//test modulus
		//	LInt a = base;

		//	MInt base_power_q = MInt(p, a);

		//	IntTools<BitCount>::InitMontgomeryMul(p, data);

		//	base_power_q = IntTools<BitCount>::MontPower(a, q, data);

		//	if (base_power_q == 1)
		//		return true;
		//	//otherwise
		//	MInt minus1 = base_power_q;
		//	minus1 = 0;
		//	minus1 = minus1 - 1;

		//	do
		//	{
		//		if (base_power_q == minus1)
		//			return true;
		//		if (base_power_q == 1)
		//			return false;
		//		if (s == 0)
		//			break;
		//		s--;
		//		//IntTools<BitCount>::MontMultiply(base_power_q, base_power_q, base_power_q, data);
		//		base_power_q = base_power_q*base_power_q;
		//	} while (true);
		//	return false;
		//}

		bool RabinTest(LInt& num, uint32_t base)
		{
			LInt& p = num;

			//decompose p-1 to 2^^s * q
			LInt q = num - 1;
			uint32_t s = 0;
			while (q.IsEven())
			{
				q = q / 2;
				s++;
			}

			//test modulus
			LInt a = base;

			MInt base_power_q(p, a);

			IntTools<BitCount>::InitMontgomeryMul(p, data);

			base_power_q = IntTools<BitCount>::MontPower(a, q, data);

			if (base_power_q == 1)
				return true;
			//otherwise

			do
			{
				if (base_power_q.GetValue() == p-1)
					return true;
				if (base_power_q == 1)
					return false;
				if (s == 0)
					break;
				s--;
				
				base_power_q = base_power_q*base_power_q;
			} while (true);
			return false;
		}

	private:

		MontData<BitCount> data;

		uint32_t testPrimes[PRIMES_COUNT] = { 2,
			3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,
			59,61,67,71,73,79,83,89,97,101,103,107,109,113,127,
			131,137,139,149,151,157,163,167,173,179,181,191,193,197,199,
			211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,
			293,307,311,313,317,331,337,347,349,353,359,367,373,379,383,
			389,397,401,409,419,421,431,433,439,443,449,457,461,463,467,
			479,487,491,499,503,509,521,523,541,547,557,563,569,571,577,
			587,593,599,601,607,613,617,619,631,641,643,647,653,659,661,
			673,677,683,691,701,709,719,727,733,739,743,751,757,761,769,
			773,787,797,809,811,821,823,827,829,839,853,857,859,863,877,
			881,883,887,907,911,919,929,937,941,947,953,967,971,977,983,
			991,997,1009,1013,1019,1021,1031,1033,1039,1049,1051,1061,1063,1069,1087,
			1091,1093,1097,1103,1109,1117,1123,1129,1151,1153,1163,1171,1181,1187,1193,
			1201,1213,1217,1223,1229,1231,1237,1249,1259,1277,1279,1283,1289,1291,1297,
			1301,1303,1307,1319,1321,1327,1361,1367,1373,1381,1399,1409,1423,1427,1429,
			1433,1439,1447,1451,1453,1459,1471,1481,1483,1487,1489,1493,1499,1511,1523,
			1531,1543,1549,1553,1559,1567,1571,1579,1583,1597,1601,1607,1609,1613,1619,
			1621,1627,1637,1657,1663,1667,1669,1693,1697,1699,1709,1721,1723,1733,1741,
			1747,1753,1759,1777,1783,1787,1789,1801,1811,1823,1831,1847,1861,1867,1871,
			1873,1877,1879,1889,1901,1907,1913,1931,1933,1949,1951,1973,1979,1987,1993,
			1997,1999,2003,2011,2017,2027,2029,2039,2053,2063,2069,2081,2083,2087,2089,
			2099,2111,2113,2129,2131,2137,2141,2143,2153,2161,2179,2203,2207,2213,2221,
			2237,2239,2243,2251,2267,2269,2273,2281,2287,2293,2297,2309,2311,2333,2339,
			2341,2347,2351,2357,2371,2377,2381,2383,2389,2393,2399,2411,2417,2423,2437,
			2441,2447,2459,2467,2473,2477,2503,2521,2531,2539,2543,2549,2551,2557,2579,
			2591,2593,2609,2617,2621,2633,2647,2657,2659,2663,2671,2677,2683,2687,2689,
			2693,2699,2707,2711,2713,2719,2729,2731,2741,2749,2753,2767,2777,2789,2791,
			2797,2801,2803,2819,2833,2837,2843,2851,2857,2861,2879,2887,2897,2903,2909,
			2917,2927,2939,2953,2957,2963,2969 };// , 2971 , 2999
	};

}