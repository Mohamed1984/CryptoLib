#pragma once

#include "LongInteger.h"
#include "ModInteger.h"
//#include <iostream>
#include <cassert>

namespace Amaan {
	template <int BitCount>
	struct MontData
	{
		LongInteger<BitCount> ninvmodr;
		int rIndex;
		LongInteger<BitCount> rinvmodn;
		LongInteger<BitCount> rmodn;
		LongInteger<BitCount> n;
		~MontData() {
			rIndex = 0;
		}
	};


	template <int BitCount>
	class IntTools
	{
	public:

		typedef LongInteger<BitCount> LInt;
		typedef ModInteger<BitCount> MInt;

		IntTools()
		{

		}
		virtual ~IntTools()
		{

		}

		//find d= m a + n b
		//inputs a,b
		//outputs
		//d : gcd
		//m : a multiplier
		//n : b multiplier
		//static void CalcGCD(LInt& a, LInt& b, LInt& d, LInt& m, LInt& n)
		//{
		//	if (a < b)
		//	{
		//		CalcGCD(b, a, d, n, m);
		//		return;
		//	}
		//	//a>b
		//	//find d= m a + n b
		//	LInt mk_2 = 1, mk_1 = 0;
		//	LInt nk_2 = 0, nk_1 = 1;

		//	LInt rk_2 = a, rk_1 = b;

		//	do {
		//		//calculate rk,qk
		//		LInt rk, qk;

		//		rk_2.FullDivision(rk_1, qk, rk);

		//		LInt zero = 0;

		//		if (rk == zero)
		//			break;

		//		LInt mk, nk;
		//		LInt temp = qk * mk_1;
		//		mk = mk_2 - temp;//qk * mk_1;
		//		temp = qk * nk_1;
		//		nk = nk_2 - temp;
		//		//end of iteration
		//		rk_2 = rk_1;	rk_1 = rk;
		//		mk_2 = mk_1;	mk_1 = mk;
		//		nk_2 = nk_1;	nk_1 = nk;
		//	} while (true);
		//	d = rk_1;
		//	m = mk_1;
		//	n = nk_1;
		//}


		//find d= m a + n b
		//inputs a,b
		//outputs
		//d : gcd
		static void CalcGCD(LInt a, LInt p, LInt& d)
		{
			assert(a != 0 && p != 0);

			//determine the common 2^n factor between a,p
			int w = 0;
			while (a.GetBit(w) == 0 && p.GetBit(w) == 0)
			{
				w++;
			}
			//divide a,p by 2^w
			a >>= w;
			p >>= w;

			LInt r = a;
			
			LInt r1 = p;

			while (true)
			{
				
				if (r.IsEven())
				{
					r >>= 1;
				}
				else if (r1.IsEven())
				{
					r1 >>= 1;
				}
				else if (r > r1)
				{
					r = r - r1;
					r >>= 1;
				}
				else if (r1 >= r)
				{
					r1 = r1 - r;
					r1 >>= 1;
				}
				if (r1 == 0)
				{
					break;
				}
			}
			d = r;
			d <<= w;
		}
		//find d= m a - n a
		//inputs a,b
		//outputs
		//d : gcd
		//m : a multiplier
		//n : b multiplier
		static void CalcGCD(LInt a, LInt p, LInt& d, LInt& m, LInt& n)
		{
			assert(a != 0 && p != 0);

			//determine the common 2^n factor between a,p
			int w = 0;
			while (a.GetBit(w) == 0 && p.GetBit(w) == 0)
			{
				w++;
			}
			//divide a,p by 2^w
			a >>= w;
			p >>= w;

			LInt r = a;
			m = 1;
			n = 0;

			LInt r1 = p;
			LInt m1 = p;
			LInt n1 = a - 1;

			while (true)
			{
				assert(m < p);
				assert(n < a);
				if (r.IsEven())
				{
					r >>= 1;
					divBy2(m, n, a, p);
				}
				else if (r1.IsEven())
				{
					r1 >>= 1;
					divBy2(m1, n1, a, p);
				}
				else if (r > r1)
				{
					r = r - r1;
					r >>= 1;
					if (m >= m1)
					{
						m = m - m1;
						assert(n > n1);
						n = n - n1;
					}
					else//m<m1
					{
						m = m + (p - m1);
						assert(a > n1);
						n = n + (a - n1);
					}
					divBy2(m, n, a, p);
				}
				else if (r1 >= r)
				{
					r1 = r1 - r;
					r1 >>= 1;
					if (m1 >= m)
					{
						m1 = m1 - m;
						assert(n1 >= n);
						n1 = n1 - n;
					}
					else
					{
						m1 = m1 + (p - m);
						assert(a >= n);
						n1 = n1 + (a - n);
					}
					divBy2(m1, n1, a, p);
				}
				if (r1 == 0)
				{
					break;
				}
			}

			d = r;
			d <<= w;
		}

		//find inverse of a mod n
		static MInt GetInverse(MInt& val)
		{
			LInt a = val.GetValue();
			LInt p = val.GetP();

			LInt m, n, d;

			CalcGCD(a, p, d, m, n);

			auto residue = m*a - n*p;


			if (d == 1)
			{
				return MInt(p, m);
			}
			else
			{
				throw SecurityException(u8"حدث خطأ أثناء حساب المعكوس");
			}
		}


		void FullDivision(uint32_t other, uint32_t& q, uint32_t& r)
		{
			//result is zero by default
			q = 0;
			r = other;

			if (*this < other)//division result is zero
				return;

			//division result is bigger than 0
			uint32_t Num = (*this);

			uint32_t Den = other;

			int shift = 0;
			while (true)
			{
				auto diff = Num - Den;
				if (diff < Den)
					break;
				Den <<= 1;
				shift++;
			}

			while (true)
			{
				if (Num >= Den)
				{
					Num = Num - Den;
					q.SetBit(shift);
				}
				if (shift == 0)
					break;
				Den >>= 1;
				shift--;
			}
			r = Num;
			return;
		}

		//montogomery multiplication stuff


		static void InitMontgomeryMul(LInt n, MontData<BitCount>& data)
		{
			LInt one = 1, zero = 0;

			//should be odd integer
			if (n.IsEven() || n <= one)
			{
				throw StoreException(u8"قيمة ن غير مناسبة");
			}

			data.n = n;

			data.rmodn = 0;

			data.rIndex = BitCount;

			do
			{
				if (n.GetBit(data.rIndex - 1) == true)
				{
					break;
				}
				data.rIndex--;
			} while (data.rIndex > 0);

			//calculate remainer of r
			data.rmodn.SetBit(data.rIndex - 1, true);
			data.rmodn = (data.rmodn - n) + data.rmodn;

			//calculate rinvmodn,ninvmodr
			//gcd


			LongInteger<2 * BitCount> d;
			LongInteger<2 * BitCount> rinv;
			LongInteger<2 * BitCount> ninv;
			LongInteger<2 * BitCount> r;
			LongInteger<2 * BitCount> nBig;

			nBig = n;
			r = 1;
			r <<= data.rIndex;

			//IntTools<2 * BitCount>::CalcGCD(nBig, r, d, ninv, rinv);
			IntTools<2 * BitCount>::CalcGCD(r, nBig, d, rinv, ninv);

			if (d != 1)
				throw StoreException(u8"فشل تجهيز عملية الضرب");

			////ninv = -ninv;

			////add bias to remove negative values
			//ninv = ninv + r;
			//rinv = rinv + nBig;
			//rinv = rinv % nBig;
			//ninv = ninv%r;
			data.rinvmodn = rinv;
			data.ninvmodr = ninv;
		}

		static LInt MontQualify(const LInt& x, const MontData<BitCount>& data)
		{
			MInt t(data.n, x);
			for (int i = 0; i < data.rIndex; i++)
				t = t + t;//t=2*t
			//MInt t = MInt(data.n, data.rmodn);
			//t = t*x;
			return (LInt)t;
		}
		//both x and y must be less than n for this algorithm to work properly
		static void MontMultiply(LInt& result, const LInt& x, const LInt& y, const MontData<BitCount>& data)
		{
			assert(x < data.n);
			assert(y < data.n);

			LInt n = data.n;
			LongInteger<2 * BitCount> t, u, nBig, q;
			LInt::multiply(x, y, t);
			LInt m;
			//calculate m=t mod 2^BitCount
			m = t;
			m = m*data.ninvmodr;
			//m mod r
			for (int i = BitCount - 1; i >= 0 && i >= data.rIndex; i--)
			{
				m.SetBit(i, false);
			}
			LInt::multiply(m, n, q);

			//check if u=t+q overflows
			LongInteger<2 * BitCount> overflowFix = 0;
			if (LongInteger<2 * BitCount>::MAX_VALUE() - q < t)
			{
				//the only case when t+q overflows is when r=2^(BitCount)
				//fix by adding rmodn
				overflowFix = data.rmodn;
			}

			u = t + q;
			u >>= data.rIndex;
			u = u + overflowFix;

			nBig = n;
			if (u > nBig)
			{
				u = u - nBig;
			}
			assert(u < nBig);

			result = u;
		}
		static LInt MontUnQualify(LInt x, MontData<BitCount>& data)
		{
			assert(data.n.IsEven() == false);
			assert(x < data.n);

			for (int i = 0; i < data.rIndex; i++)
			{
				//x = x / 2
				if (x.IsEven())
					x >>= 1;
				else
				{
					x = (x >> 1) + (data.n >> 1);
					x = x + 1;
				}
			}
			return x;


			/*LInt n = data.n;

			MInt z = MInt(n, data.rinvmodn);

			z = z*x;

			return (LInt)z;*/
		}

		static LongInteger<BitCount> MontPower(LongInteger<BitCount> base, LongInteger<BitCount> power, MontData<BitCount>& data)
		{

			assert(base < data.n);

			LInt result;

			result = 1;

			LInt factor = MontQualify(base, data);

			result = MontQualify(result, data);

			int squaringCount = 0;
			for (int i = 0; i < BitCount; i++)
			{
				if (power.GetBit(i) == true)
				{
					for (int j = 0; j < squaringCount; j++)
						MontMultiply(factor, factor, factor, data);

					MontMultiply(result, result, factor, data);
					squaringCount = 0;
				}

				squaringCount++;
			}
			result = MontUnQualify(result, data);

			return result;
		}

	private:

		static void divBy2(LInt& m, LInt& n, LInt a, LInt p)
		{
			assert(!(p.IsEven() == true && a.IsEven() == true));

			if (p.IsEven() == false && m.IsEven())
			{
				assert(n.IsEven() == true);
				m >>= 1;
				n >>= 1;
			}
			else if (p.IsEven() == false)
			{
				assert(n.IsEven() == a.IsEven());
				assert(m.IsEven() == p.IsEven());

				bool mCarry = (p.IsEven() == false);
				bool nCarry = (a.IsEven() == false);

				m >>= 1;
				n >>= 1;
				p >>= 1;
				a >>= 1;

				m = m + p;
				n = n + a;

				//check these
				if (mCarry)
					m = m + 1;
				if (nCarry)
					n = n + 1;
			}
			else if (p.IsEven() && n.IsEven())//a is odd && n is even
			{
				assert(m.IsEven() == true);
				m >>= 1;
				n >>= 1;
			}
			else if (p.IsEven())//a is odd && n is odd
			{
				assert(n.IsEven() == a.IsEven());
				assert(m.IsEven() == p.IsEven());

				bool mCarry = (p.IsEven() == false);
				bool nCarry = (a.IsEven() == false);

				m >>= 1;
				n >>= 1;
				p >>= 1;
				a >>= 1;

				m = m + p;
				n = n + a;

				//check these
				if (mCarry)
					m = m + 1;
				if (nCarry)
					n = n + 1;
			}
			else
			{
				assert(false);
			}
		}
	};
}
