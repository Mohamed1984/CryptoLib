#pragma once
#include "LongInteger.h"

namespace Amaan {
	template<int BitCount>
	class ModInteger
	{
	public:
		/*ModInteger(LongInteger<BitCount>& Pval)
		{
			P = Pval;
			value = 0;
		}*/
		virtual ~ModInteger()
		{

		}


		ModInteger(const LongInteger<BitCount>& Pval, const LongInteger<BitCount>& val)
		{
			P = Pval;
			value = val;
			if (value >= P)
				value = value % P;

		}


		ModInteger<BitCount>& operator=(const LongInteger<BitCount>& val)
		{
			value = val;

			if (value >= P)
				value = value % P;
			
			return (*this);
		}
		
		ModInteger<BitCount>& operator+=(const ModInteger<BitCount>& other)
		{
			LongInteger<BitCount> zero = 0;
			//if (value >= P || value < zero)
			//	value = value % P;

			LongInteger<BitCount> oval = other.value;

			//if (other.value >= P || other.value < zero)
			//	oval = other.value%P;

			LongInteger<BitCount>& a = value;
			LongInteger<BitCount>& b = oval;
			LongInteger<BitCount> t1 = P - b;

			if (a < t1)
				value = a + b;
			else if (a > t1)
				value = a - t1;
			else
				value = 0;
			return (*this);
		}
		ModInteger<BitCount> operator+(const ModInteger<BitCount>& other)
		{
			ModInteger<BitCount> result(P, LongInteger<BitCount>());
			result = (*this);
			result += other;
			return result;
		}
		
		
		ModInteger<BitCount>& operator-=(const ModInteger<BitCount>& other)
		{
			LongInteger<BitCount> zero = 0;

			//if (value >= P || value < zero)
			//	value = value%P;

			LongInteger<BitCount> oval = other.value;

			//if (other.value >= P || other.value < zero)
			//	oval = other.value%P;

			LongInteger<BitCount>& a = value;
			LongInteger<BitCount>& b = oval;

			LongInteger<BitCount> Pma = b - a;

			if (a > b)
				value = a - b;
			else if (a == b)
				value = 0;
			else
				value = P - Pma;

			return (*this);
		}
		ModInteger<BitCount> operator-(const ModInteger<BitCount>& other)
		{
			ModInteger<BitCount> result(P, LongInteger<BitCount>());
			result = (*this);
			result -= other;
			return result;
		}
		
		
		ModInteger<BitCount> operator-()
		{
			ModInteger<BitCount> result(P, LongInteger<BitCount>());
			result.value = P - value;
			return result;
		}

		ModInteger<BitCount> operator-(uint32_t other)
		{
			ModInteger<BitCount> otherNum = (*this);
			otherNum = other;

			ModInteger<BitCount> result(P, LongInteger<BitCount>());
			result = (*this);
			result -= otherNum;
			return result;
		}

		ModInteger<BitCount> operator+(const LongInteger<BitCount>& other)
		{
			ModInteger<BitCount> result(P, other);
			result += (*this);
			return result;
		}
		ModInteger<BitCount> operator-(const LongInteger<BitCount>& other)
		{
			ModInteger<BitCount> result(P, value);
			ModInteger<BitCount> otherVal(P, other);
			result -= otherVal;
			return result;
		}

		
		ModInteger<BitCount>& operator*=(const ModInteger<BitCount>& other)
		{

			*this = *this * other;
			return *this;
		}

		ModInteger<BitCount> operator*(const ModInteger<BitCount>& other)
		{

			ModInteger result(P, LongInteger<BitCount>());
			result = 0;
			ModInteger factor(P, LongInteger<BitCount>());
			factor = (*this);

			for (int i = 0; i < BitCount; i++)
			{
				if (other.value.GetBit(i) == true)
				{
					result += factor;
				}
				factor = factor + factor;

			}
			return result;
		}

		ModInteger<BitCount> operator*(const LongInteger<BitCount>& other)
		{

			ModInteger result(P, LongInteger<BitCount>());
			result = 0;
			ModInteger factor(P, LongInteger<BitCount>());
			factor = (*this);

			for (int i = 0; i < BitCount; i++)
			{
				if (other.GetBit(i) == true)
				{
					result += factor;
				}
				//factor.multiplyMeByTwo();
				factor = factor + factor;

			}
			return result;
		}

		ModInteger<BitCount> Power(const ModInteger<BitCount>& power)
		{
			ModInteger result(P, LongInteger<BitCount>());
			result = (LongInteger<BitCount>)1;
			ModInteger factor = *this;

			for (int i = 0; i < BitCount; i++)
			{
				if (power.value.GetBit(i) == true)
				{
					result = result*factor;
				}
				factor = factor*factor;
			}
			return result;
		}


		ModInteger<BitCount> Power(const LongInteger<BitCount>& powerInt)
		{
			ModInteger<BitCount> power = ModInteger<BitCount>(P, powerInt);

			ModInteger result(P, LongInteger<BitCount>());

			result = (LongInteger<BitCount>)1;

			ModInteger factor = *this;

			for (int i = 0; i < BitCount; i++)
			{
				if (power.value.GetBit(i) == true)
				{
					result = result*factor;
				}
				factor = factor*factor;
			}
			return result;
		}

		bool operator== (const ModInteger<BitCount>& other)
		{
			return value == other.value;
		}

		bool operator== (uint32_t other)
		{
			ModInteger<BitCount> otherNum = (*this);
			otherNum = other;
			return value == otherNum.value;
		}

		bool operator< (const ModInteger<BitCount>& other)
		{
			return value < other.value;
		}
		bool operator> (const ModInteger<BitCount>& other)
		{
			return value > other.value;
		}
		bool operator>= (const ModInteger<BitCount>& other)
		{
			return value >= other.value;
		}
		bool operator<= (const ModInteger<BitCount>& other)
		{
			return value <= other.value;
		}

		/*inline ModInteger& operator <<=(int shift)
		{
			value <<= shift;
			return *this;
		}

		inline ModInteger& operator >>=(int shift)
		{
			value >>= shift;
			return *this;
		}*/

		operator std::string()
		{


			return (string)value;
		}

		operator LongInteger<BitCount>()
		{
			return value;
		}

		LongInteger<BitCount> GetValue()
		{
			return value;
		}
		LongInteger<BitCount> GetP()
		{
			return P;
		}

		inline bool IsEven()
		{
			return value.IsEven();
		}
	private:
		//void multiplyMeByTwo()
		//{
		//	auto Pv = P - value;
		//	if (Pv > value)
		//	{
		//		//simply shift
		//		value <<= 1;
		//	}
		//	else
		//	{
		//		value = value - Pv;
		//	}
		//}
	private:
		LongInteger<BitCount> value;
		LongInteger<BitCount> P;
	};
}
