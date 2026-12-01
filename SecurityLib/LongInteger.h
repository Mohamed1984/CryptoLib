#pragma once

#include "basic.h"
#include <cassert>
#include "RNG.h"
#include <string>
#include <vector>

namespace Amaan {
//the word type
typedef uint32_t word_t;
//the wide word type
typedef uint64_t w_word_t;


template<int BitCount>
class LongInteger
{
#define N (BitCount / (sizeof(word_t)*8))
public:
	//default length is 256-bit integer
	LongInteger()
	{
		overflow = false;
		for (int i = 0; i < N; i++)
			data[i] = 0;
	}

	LongInteger(std::initializer_list<word_t> lst)
	{
		//auto wordLength = sizeof(word_t);
		//N = BitCount / (wordLength * 8);
		overflow = false;

		int i = 0;
		for (auto& e : lst)
		{
			data[i] = e;
			i++;
		}
		for (; i < N; i++)
		{
			data[i] = 0;
		}
	}

	LongInteger(const std::vector<uint32_t>& value)
	{
		overflow = false;
		if (value.size() > BitCount / 32)
			throw SizeException(u8"حجم الرقم غير سليم");

		for (int i = 0; i<value.size(); i++)
		{
			data[i] = value[i];
		}
		for (int i = value.size(); i<BitCount / (sizeof(word_t)*8); i++)
		{
			data[i] = 0;
		}
	}

	LongInteger(word_t value)
	{
		overflow = false;
		(*this) = value;
	}
	
	virtual ~LongInteger()
	{
		for (int i = 0; i < N; i++)
			data[i] = 0;
	}

	void FromByteArray(uint8_t* byteData)
	{
		word_t word;
		for (int i = 0; i < N; i++)
		{
			word = byteData[4 * i];
			word |= (uint32_t)byteData[4 * i + 1] << 8;
			word |= (uint32_t)byteData[4 * i + 2] << 16;
			word |= (uint32_t)byteData[4 * i + 3] << 24;
			data[i] = word;
		}
	}

	void ToByteArray(uint8_t* byteData, bool littleEndian = true) const
	{
		if (littleEndian == true)
		{
			word_t word;
			for (int i = 0; i < N; i++)
			{
				word = data[i];
				byteData[4 * i] = word & 0xff;
				byteData[4 * i + 1] = (word & 0xff00) >> 8;
				byteData[4 * i + 2] = (word & 0xff0000) >> 16;
				byteData[4 * i + 3] = (word & 0xff000000) >> 24;
			}
		}
		else//big endian
		{
			word_t word;
			for (int i = 0; i < N; i++)
			{
				word = data[N - 1 -i];
				byteData[4 * i] = (word >> 24) & 0xff;
				byteData[4 * i + 1] = (word >> 16) & 0xff;
				byteData[4 * i + 2] = (word >> 8) & 0xff;
				byteData[4 * i + 3] = word & 0xff;
			}
		}
	}

	inline LongInteger<BitCount> operator &(const LongInteger<BitCount>& other)
	{
		LongInteger<BitCount> result;
		for (int i = 0; i < N; i++)
		{
			word_t a = data[i];
			word_t b = other.data[i];
			word_t c = a & b;
			result.data[i] = c;
		}
		return result;
	}


	inline LongInteger<BitCount> operator |(const LongInteger<BitCount>& other)
	{
		LongInteger<BitCount> result;
		for (int i = 0; i < N; i++)
		{
			word_t a = data[i];
			word_t b = other.data[i];
			word_t c = a | b;
			result.data[i] = c;
		}
		return result;
	}

	inline LongInteger<BitCount> operator ^(const LongInteger<BitCount>& other)
	{
		LongInteger<BitCount> result;
		for (int i = 0; i < N; i++)
		{
			word_t a = data[i];
			word_t b = other.data[i];
			word_t c = a ^ b;
			result.data[i] = c;
		}
		return result;
	}

	inline LongInteger<BitCount> operator ~()
	{
		LongInteger<BitCount> result;
		for (int i = 0; i < N; i++)
		{
			word_t a = data[i];
			word_t c = ~a;
			result.data[i] = c;
		}
		return result;
	}


	inline LongInteger<BitCount> operator <<(int n) const
	{
		LongInteger<BitCount> result = (*this);
		result.shiftLeft(n);
		return result;
	}


	inline LongInteger<BitCount> operator >> (int n) const
	{
		LongInteger<BitCount> result = (*this);
		result.shiftRight(n);
		return result;
	}


	inline LongInteger<BitCount>& operator <<=(int n)
	{
		shiftLeft(n);
		return *this;
	}


	inline LongInteger<BitCount>& operator >>=(int n)
	{
		shiftRight(n);
		return *this;
	}


	inline LongInteger<BitCount> operator+(const LongInteger<BitCount>& other)
	{
		LongInteger<BitCount> result;

		uint32_t carry = 0;
		for (int i = 0; i < N; i++)
		{
			w_word_t a = data[i];
			w_word_t b = other.data[i];
			w_word_t c = a + b + carry;
			word_t c32 = c &(0xffffffff);//lower 32 bits
			result.data[i] = c32;

			if (c & 0x100000000)
				carry = 1;
			else
				carry = 0;
		}
		if (carry == 1)
			result.overflow = true;
		else
			result.overflow = false;

		return result;
	}


	inline LongInteger<BitCount> operator-(const LongInteger<BitCount>& other)
	{
		//the same as add but we 2's complement other
		LongInteger<BitCount> result;

		int carry = 1;
		for (int i = 0; i < N; i++)
		{
			w_word_t a = data[i];
			w_word_t b = other.data[i] ^ 0xffffffff;
			w_word_t c = a + b + carry;
			word_t c32 = c &(0xffffffff);//lower 32 bits
			result.data[i] = c32;

			if (c & 0x100000000)
				carry = 1;
			else
				carry = 0;
		}
		if (carry == 0)
			overflow = true;
		else
			overflow = false;

		return result;
	}

	inline LongInteger<BitCount> operator-(uint32_t other)
	{
		//the same as add but we 2's complement other
		LongInteger<BitCount> result;

		int carry = 1;
		//iteration i=0
		w_word_t a = data[0];
		w_word_t b = other ^ 0xffffffff;
		w_word_t c = a + b + carry;
		word_t c32 = c &(0xffffffff);//lower 32 bits
		result.data[0] = c32;

		if (c & 0x100000000)
			carry = 1;
		else
			carry = 0;
		//other iterations
		for (int i = 1; i < N; i++)
		{
			w_word_t a = data[i];
			w_word_t c = a + carry + 0xffffffff;
			word_t c32 = c &(0xffffffff);//lower 32 bits
			result.data[i] = c32;

			if (c & 0x100000000)
				carry = 1;
			else
				carry = 0;
		}
		if (carry == 0)
			overflow = true;
		else
			overflow = false;

		return result;
	}

	inline LongInteger<BitCount> operator+(uint32_t other)
	{
		//the same as add but we 2's complement other
		LongInteger<BitCount> result;
		result = (*this);

		int carry = 0;
		//iteration i=0
		w_word_t a = data[0];
		w_word_t b = other;
		w_word_t c = a + b;
		word_t c32 = c &(0xffffffff);//lower 32 bits
		result.data[0] = c32;

		if (c & 0x100000000)
			carry = 1;
		else
			carry = 0;

		//other iterations
		if (carry == 1)
		{
			for (int i = 1; i < N; i++)
			{
				result.data[i] = data[i] + 1;
				if (result.data[i] != 0)
					break;
			}
		}
		
		if (carry == 1)
			result.overflow = true;
		else
			result.overflow = false;

		return result;
	}

	inline LongInteger<BitCount> operator-()
	{
		LongInteger<BitCount> zero;

		return zero - (*this);
	}


	LongInteger<BitCount> operator*(const LongInteger<BitCount>& other)
	{
		LongInteger<BitCount> cH, cL;
		multiply((*this), other, cL, cH);
		return cL;
	}
	//LongInteger<BitCount> operator*(LongInteger<BitCount>& other)
	//{
	//	LongInteger<BitCount> result;
	//	result = 0;
	//	bool overflow = false;

	//	for (int i = 0; i < N; i++)
	//	{
	//		for (int j = 0; j < N; j++)
	//		{
	//			w_word_t a = data[i];
	//			w_word_t b = other.data[j];
	//			w_word_t c = a*b;
	//			//w_word_t clow = c &(0xffffffff);//lower 32 bits
	//			//w_word_t chigh = (c>>32) & (0xffffffff);//lower 32 bits
	//			if (i + j < N - 1)
	//			{
	//				w_word_t w_word = result.data[i + j + 1];
	//				w_word <<= 32;
	//				w_word += result.data[i + j];

	//				bool carry = false;
	//				//check for carry
	//				if ((W_WORD_T_MAX - w_word) < c)
	//					carry = true;

	//				w_word = w_word + c;
	//				result.data[i + j] = w_word &(0xffffffff);
	//				result.data[i + j + 1] = ((w_word >> 32) & (0xffffffff));
	//				//propagate carry
	//				if (carry == true)
	//				{
	//					for (int q = i + j + 2; q < N; q++)
	//					{
	//						result.data[q]++;
	//						if (result.data[q] != 0)//if new carry didn't happen
	//							break;
	//						if (q == N - 1)
	//							overflow = true;
	//					}
	//				}
	//			}
	//			else if (i + j < N)//i+j==N-1
	//			{
	//				w_word_t word = result.data[i + j];
	//				word = word + c;
	//				result.data[i + j] = word & 0xffffffff;
	//				
	//				if ((word>>32) & 0xffffffffl != 0)
	//					overflow = true;
	//			}
	//			else if (i + j >= N)
	//			{
	//				if (c!=0)
	//					overflow = true;
	//			}
	//		}
	//	}
	//	result.overflow = overflow;
	//	return result;
	//}
	//
	/*void multiply(LongInteger<BitCount>& a, LongInteger<BitCount>& b, LongInteger<BitCount>& resultLow, LongInteger<BitCount>& resultHigh)
	{
		word_t result[2 * N];

		for (int i = 0; i < 2 * N; i++)
			result[i] = 0;

		for (int i = 0; i < N; i++)
		{
			word_t carry = 0;
			for (int j = 0; j < N; j++)
			{
				w_word_t a = data[i];
				w_word_t b = other.data[j];
				w_word_t c = a*b + result[i+j] + carry;

				result[i + j] = c &(0xffffffff);//lower 32 bits
				carry = (c>>32) & (0xffffffff);//lower 32 bits
			}
			for (int j = N; j < 2*N && carry!=0; j++)
			{
				assert(i + j < 2 * N );

				w_word_t c = result[i+j] + carry;

				result[i + j] = c &(0xffffffff);//lower 32 bits

				carry = (c >> 32) & (0xffffffff);//lower 32 bits
			}
		}

		return result;
	}*/

	static void multiply(const LongInteger<BitCount>& a, const LongInteger<BitCount>& b, LongInteger<2 * BitCount>& result)
	{
		word_t resultData[2 * N];
		word_t temp[2 * N];

		multiply(a.data, b.data, resultData, N, temp);

		for (int i = 0; i < 2 * N; i++)
		{
			result.data[i] = resultData[i];
		}
	}

	static void multiply(const LongInteger<BitCount>& a,const LongInteger<BitCount>& b, LongInteger<BitCount>& resultLow, LongInteger<BitCount>& resultHigh)
	{
		word_t result[2 * N];
		word_t temp[2 * N];

		multiply(a.data, b.data, result, N, temp);

		for (int i = 0; i < N; i++)
		{
			resultLow.data[i] = result[i];
			resultHigh.data[i] = result[i + N];
		}
	}


	LongInteger<BitCount> operator/(const LongInteger<BitCount>& other)
	{
		LongInteger<BitCount> q,r,ret;
		ret = *this;
		ret.FullDivision(other, q,r);
		return q;
	}


	LongInteger<BitCount> operator/(uint32_t otherNum)
	{
		LongInteger<BitCount> other,result;
		result = *this;
		other = otherNum;
		LongInteger<BitCount> q, r;
		result.FullDivision(other, q, r);
		return q;
	}
	LongInteger<BitCount> operator%(const LongInteger<BitCount>& other)const
	{
		LongInteger<BitCount> q, r,ret;
		ret = *this;
		ret.FullDivision(other, q, r);
		return r;
	}

	LongInteger<BitCount> Power(const LongInteger<BitCount>& other)
	{
		LongInteger<BitCount> result = 1;
		LongInteger<BitCount> factor = *this;

		for (int i = 0; i < BitCount; i++)
		{
			if (other.GetBit(i))
			{
				result = result*factor;
			}
			factor = factor*factor;
		}

		return result;
	}

	bool operator<(const LongInteger<BitCount>& other) const 
	{
		for (int i = N - 1; i >= 0; i--)
		{
			if (data[i] < other.data[i])
				return true;
			else if (data[i] > other.data[i])
				return false;
		}
		//if equal
		return false;
	}

	bool operator<(uint32_t other)const 
	{
		for (int i = N - 1; i >= 1; i--)
		{
			if (data[i] > 0)
				return false;
		}
		//if equal
		if (data[0] < other)
		{
			return true;
		}
		return false;
	}

	bool operator<=(const LongInteger<BitCount>& other)const 
	{
		for (int i = N - 1; i >= 0; i--)
		{
			if (data[i] < other.data[i])
				return true;
			else if (data[i] > other.data[i])
				return false;
		}
		//if equal
		return true;
	}


	bool operator>(const LongInteger<BitCount>& other)const 
	{
		for (int i = N - 1; i >= 0; i--)
		{
			if (data[i] > other.data[i])
				return true;
			else if (data[i] < other.data[i])
				return false;
		}
		//if equal
		return false;
	}


	bool operator>=(const LongInteger<BitCount>& other)const 
	{
		for (int i = N - 1; i >= 0; i--)
		{
			if (data[i] > other.data[i])
				return true;
			else if (data[i] < other.data[i])
				return false;
		}
		//if equal
		return true;
	}


	bool operator==(const LongInteger<BitCount>& other)const 
	{
		for (int i = N - 1; i >= 0; i--)
		{
			if (data[i] != other.data[i])
				return false;
		}
		//if equal
		return true;
	}

	bool operator==(uint32_t other)const 
	{
		for (int i = N - 1; i >= 1; i--)
		{
			if (data[i] != 0)
				return false;
		}
		if (data[0] != other)
			return false;
		//if equal
		return true;
	}

	bool operator!=(uint32_t other) const 
	{
		return !(*this == other);
	}

	bool operator!=(const LongInteger<BitCount>& other)const 
	{
		return !(*this == other);
	}

	void GenerateRandomly(RNG& ran)
	{

		//ran.seed(time(nullptr));
		for (auto& val : data)
		{
			val = ran.GenerateInt32();
		}
	}

	void GenerateRandomly(RNG& ran, int bitSize)
	{
		int words = bitSize / (sizeof(word_t) * 8);
		int extraBits = bitSize % (sizeof(word_t) * 8);
		word_t last_mask = 0xffffffff;
		if (extraBits > 0)
		{
			words++;
			last_mask = word_t(0x1) << extraBits;
			last_mask = last_mask - 1;
		}

		for (int i = 0; i < words; i++)
		{
			data[i] = ran.GenerateInt32();
		}
		data[words - 1] &= last_mask;
		//clear the words above the requested size
		for (int i = words; i < (int)N; i++)
		{
			data[i] = 0;
		}
	}

	void SetBit(int bitPos, bool set = true)
	{
		int wordSize = sizeof(word_t) * 8;
		int wordPos = bitPos / wordSize;
		int bitOffset = bitPos % wordSize;

		if (set)
			data[wordPos] |= (word_t(0x1) << bitOffset);
		else
			data[wordPos] &= ~(word_t(0x1) << bitOffset);
	}
	bool GetBit(int bitPos)const 
	{
		int wordSize = sizeof(word_t) * 8;
		int wordPos = bitPos / wordSize;
		int bitOffset = bitPos % wordSize;



		if ((data[wordPos] & (word_t(0x1) << bitOffset)) != 0)
			return true;

		return false;
	}


	template<int OtherBitCount>
	friend class LongInteger;

	template<int OtherBitCount>
	LongInteger<BitCount>& operator=(const LongInteger<OtherBitCount>& other)
	{
#define	otherN	(OtherBitCount/(8*sizeof(word_t)))
		if (otherN < N)
		{
			for (int i = 0; i < otherN; i++)
			{
				data[i] = other.data[i];
			}
			for (int i = otherN; i < N; i++)
			{
				data[i] = 0;
			}
		}
		else
		{
			for (int i = 0; i < N; i++)
			{
				data[i] = other.data[i];
			}
		}
		return (*this);

#undef	otherN
	}

	LongInteger<BitCount>& operator=(word_t value)
	{
		data[0] = value;
		for (int i = 1; i < N; i++)
		{
			data[i] = 0;
		}
		return (*this);
	}

	

	static LongInteger<BitCount> FromHexString(std::string number)
	{
		LongInteger<BitCount> ret;
		ret = 0;
		LongInteger<BitCount> sixteen;
		sixteen = 16;
		for (int i = 0; i < number.size(); i++)
		{
			ret = ret * sixteen;
			int digit = number[i];

			if (digit >= '0' && digit <= '9')
			{
				digit = digit - '0';
			}
			else if (digit >= 'a' && digit <= 'f')
			{
				digit = digit - 'a' + 0xa;
			}
			else if (digit >= 'A' && digit <= 'F')
			{
				digit = digit - 'A' + 0xa;
			}
			else
			{
				digit = 0;
			}
			LongInteger<BitCount> otherInt;
			otherInt = digit;
			ret = ret + digit;
		}

		return ret;
	}

	inline bool IsEven() const
	{
		return (data[0] & 0x1) == 0;
	}


	//conversion functions
	LongInteger<BitCount>& operator=(std::string number)
	{
		LongInteger<BitCount>& th = *this;
		LongInteger<BitCount> temp;
		th = 0;
		LongInteger<BitCount> ten;
		ten = 10;
		for (int i = 0; i < number.size(); i++)
		{
			th = th * ten;
			int digit = number[i] - '0';
			temp = digit;
			th = th + temp;
		}

		return th;
	}

	explicit operator std::string()
	{
		
		std::string result;
		bool hexBase = false;
		if (hexBase)
		{
			result.resize(BitCount / 4);
			char convData[]{ '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F' };

			for (int i = 0; i < N; i++)
			{
				auto& val = data[i];
				result[2 * i] = convData[val & 0xf];
				result[2 * i + 1] = convData[(val >> 8) & 0xf];
				result[2 * i + 2] = convData[(val >> 16) & 0xf];
				result[2 * i + 3] = convData[(val >> 24) & 0xf];
			}
			return result;
		}
		else//decimal
		{

			LongInteger<BitCount> res, rem, zero, ten;
			zero = 0;
			ten = 10;
			res = (*this);
			do
			{
				rem = res%ten;

				std::string temp = "";
				temp += (char)('0' + rem.data[0]);
				temp += result;
				result = temp;

				res = res / ten;
			} while (res != zero);
			return result;
		}
	}

	LongInteger<BitCount>& operator=(const std::vector<uint32_t>& number)
	{
		int size = number.size() < BitCount / 32 ? number.size() : BitCount / 32;
		for (int i = 0; i < size; i++)
		{
			data[i] = number[i];
		}
		for (int i = size; i < BitCount/32; i++)
		{
			data[i] = 0;
		}
		return (*this);
	}
	
	explicit operator std::vector<uint32_t>()
	{
		std::vector<uint32_t> ret;
		for (int i=0;i<BitCount/(32);i++)
		{
			auto& e = data[i];
			ret.push_back(e);
		}
		return ret;
	}

	void FullDivision(const LongInteger<BitCount>& other, LongInteger<BitCount>& q, LongInteger<BitCount>& r)
	{
		//result is zero by default
		q = 0;
		r = (*this);

		if (*this < other)//division result is zero
			return;

		//division result is bigger than 0
		LongInteger<BitCount> Num = (*this);

		LongInteger<BitCount> Den = other;


		int leadingNumBit = Num.getLeadingOnePosition();
		int leadingDenBit = Den.getLeadingOnePosition();

		int shift = leadingNumBit - leadingDenBit;

		Den <<= shift;


		/*shift = 0;
		while (true)
		{
			auto diff = Num - Den;
			if (diff < Den)
				break;
			Den <<= 1;
			shift++;
		}*/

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

	bool Overflow()
	{
		return overflow;
	}

	inline static LongInteger<BitCount> MAX_VALUE()
	{
		LongInteger<BitCount> max;
		for (int i = 0; i < N; i++)
			max.data[i] = -1;
		return max;
	}
private:
	word_t data[N];
	//flags
	bool overflow;

private:
	inline void shiftLeft(int n)
	{
		int wordSize = sizeof(word_t) * 8;
		int wordShift = n / wordSize;
		int bitShift = n % wordSize;

		for (int i = N - 1; i >= wordShift; i--)
		{
			w_word_t high = data[i - wordShift];
			w_word_t low = 0;

			if (i > wordShift)
				low = data[i - wordShift - 1];

			w_word_t value = low;
			value |= (high << 32);
			value = value << bitShift;
			data[i] = (value >> 32 & 0xffffffff);
		}
		for (int i = 0; i < wordShift; i++)
		{
			data[i] = 0;
		}
	}


	inline void shiftRight(int n)
	{
		int wordSize = sizeof(word_t) * 8;

		int wordShift = n / wordSize;

		int bitShift = n % wordSize;

		for (int i = 0; i < N - wordShift; i++)
		{
			w_word_t low = data[i + wordShift];

			w_word_t high = 0;

			if (i < N - wordShift - 1)
				high = data[i + wordShift + 1];

			w_word_t value = low;

			value |= (high << 32);

			value = value >> bitShift;

			data[i] = (value & 0xffffffff);
		}

		for (int i = 0; i < wordShift; i++)
		{
			data[N - 1 - i] = 0;
		}
	}


	inline int getLeadingOnePosition()
	{

		int pos = BitCount - 1;
		int word_tBitCount = sizeof(word_t) * 8;
		//work on word_t scale
		int i;
		for (i = N - 1; i >= 0; i--)
		{
			if (data[i] == 0)
			{
				pos -= word_tBitCount;
			}
			else//if data[i] is non zero
				break;
		}

		//work on bit scale
		for (int j = word_tBitCount - 1; j >= 0; j--)
		{
			word_t mask = 0x1 << j;

			if ((data[i] & mask) == 0)
				pos--;
			else
				break;
		}
		return pos;
	}

	//array temp is of the same size as result and used for temporary calculations
	static void multiply(const word_t a[], const word_t b[], word_t result[], int length, word_t temp[])
	{
		if (length == 4)
		{
			/*w_word_t a0 = a[0];
			w_word_t b0 = b[0];
			w_word_t a1 = a[1];
			w_word_t b1 = b[1];

			w_word_t a0b0 = a0 * b0;
			w_word_t a1b0 = a1 * b0;
			w_word_t a0b1 = a0 * b1;
			w_word_t a1b1 = a1 * b1;

			result[0] = a0b0 & 0xffffffff;
			a0b0 >>= 32;
			w_word_t t1 = a0b0 + a1b0 + a0b1;
			//does the previous operation overflows?
			bool carry = false;
			//~a1b0=INT_MAX-a1b0
			//a0b0+a0b1 never overflows
			if (~a1b0 < a0b0 + a0b1)
				carry = true;

			result[1] = t1 & 0xffffffff;
			t1 >>= 32;
			t1 = t1 + a1b1;
			result[2] = t1 & 0xffffffff;
			result[3] = t1 >> 32;
			if (carry)
				result[3]++;
				*/

			w_word_t a0 = a[0];
			w_word_t b0 = b[0];
			w_word_t a1 = a[1];
			w_word_t b1 = b[1];
			w_word_t a2 = a[2];
			w_word_t b2 = b[2];
			w_word_t a3 = a[3];
			w_word_t b3 = b[3];


			w_word_t a0b0 = a0 * b0;
			w_word_t a0b1 = a0 * b1;
			w_word_t a0b2 = a0 * b2;
			w_word_t a0b3 = a0 * b3;

			w_word_t a1b0 = a1 * b0;
			w_word_t a1b1 = a1 * b1;
			w_word_t a1b2 = a1 * b2;
			w_word_t a1b3 = a1 * b3;

			w_word_t a2b0 = a2 * b0;
			w_word_t a2b1 = a2 * b1;
			w_word_t a2b2 = a2 * b2;
			w_word_t a2b3 = a2 * b3;

			w_word_t a3b0 = a3 * b0;
			w_word_t a3b1 = a3 * b1;
			w_word_t a3b2 = a3 * b2;
			w_word_t a3b3 = a3 * b3;


			w_word_t carry = 0;
			w_word_t sum = 0;
			w_word_t temp = 0;

			sum = a0b0;
			result[0] = sum & 0xffffffff;
			sum >>= 32;

			sum = sum + a1b0;
			if (~sum < a0b1)
				carry++;
			sum = sum + a0b1;
			result[1] = sum & 0xffffffff;
			sum >>= 32;

			sum = sum + a0b2;
			if (~sum < a1b1)
				carry += (0x1i64 << 32);
			sum = sum + a1b1;
			if (~sum < a2b0)
				carry += (0x1i64 << 32);
			sum = sum + a2b0;
			result[2] = sum & 0xffffffff;
			sum >>= 32;

			sum = sum + a0b3;
			temp = 0;
			if (~sum < carry)
				temp = 1;
			sum = sum + carry;
			carry = temp;
			if (~sum < a1b2)
				carry++;
			sum = sum + a1b2;
			if (~sum < a2b1)
				carry++;
			sum = sum + a2b1;
			if (~sum < a3b0)
				carry++;
			sum = sum + a3b0;
			result[3] = sum & 0xffffffff;
			sum >>= 32;

			sum = sum + a1b3;
			if (~sum < a2b2)
				carry += (0x1i64 << 32);
			sum = sum + a2b2;
			if (~sum < a3b1)
				carry += (0x1i64 << 32);
			sum = sum + a3b1;
			result[4] = sum & 0xffffffff;
			sum >>= 32;


			sum = sum + a2b3;
			temp = 0;
			if (~sum < carry)
				temp = 1;
			sum = sum + carry;
			carry = temp;
			if (~sum < a3b2)
				carry++;
			sum = sum + a3b2;
			result[5] = sum & 0xffffffff;
			sum >>= 32;


			sum = sum + a3b3;
			result[6] = sum & 0xffffffff;
			sum >>= 32;

			sum = sum + carry;
			result[7] = sum;
			//assert the high word of sum is zero
			assert((sum & ~(0xffffffffi64)) == 0);

		}
		else
		{
			bool positive = false;

			int cmpA = compareArray(a, a + length / 2, length / 2);
			int cmpB = compareArray(b, b + length / 2, length / 2);
			//check if a1-a0 and b0-b1 are positive or negative
			if (cmpA > 0)
			{
				subArrays(a, a + length / 2, result, length / 2);
			}
			else
			{
				subArrays(a + length / 2, a, result, length / 2);
				positive = !positive;
			}
			if (cmpB > 0)
			{
				subArrays(b, b + length / 2, result + length, length / 2);
			}
			else
			{
				subArrays(b + length / 2, b, result + length, length / 2);
				positive = !positive;
			}

			//perform the three multiplications
			//calculate (a0-a1)*(b0-b1)
			multiply(result, result + length, temp, length / 2, temp + length);
			//calculate a0*b0
			multiply(a, b, result, length / 2, temp + length);
			//calculate a1*b1
			multiply(a + length / 2, b + length / 2, result + length, length / 2, temp + length);
			//merge the results
			//add a0b0,a1b1
			word_t carry = addArrays(result, result + length, temp + length, length);
			//add a0b0+a1b1 to result
			carry += addArrays(result + length / 2, temp + length, result + length / 2, length);

			propagateCarry(result + 3 * (length / 2), result + 3 * (length / 2), carry, length / 2);

			//add (a0-a1)*(b0-b1) with appropriate polarity
			carry = 0;
			//if the term is positive set carry to zero
			if (positive == true)
			{
				carry = addArrays(result + length / 2, temp, result + length / 2, length);
				propagateCarry(result + 3 * (length / 2), result + 3 * (length / 2), carry, length / 2);
			}
			else//if the term is negative negate it and set carry to 1
			{
				//negate (a0-a1)*(b0-b1)
				carry = 1;
				complementArray(temp, temp, length);
				for (int i = length; i < 3 * (length / 2); i++)
				{
					temp[i] = -1;//0xffffffff
				}
				addArrays(result + length / 2, temp, result + length / 2, 3 * (length / 2), carry);
				assert(carry == 1);
			}
		}
	}

	inline static int compareArray(const word_t a[],const word_t b[], int length)
	{
		for (int i = length - 1; i >= 0; i--)
		{
			if (a[i] > b[i])
				return 1;
			if (a[i] < b[i])
				return -1;
		}
		return 0;
	}
	//compute a-b
	//assume a > b
	inline static  void subArrays(const word_t a[],const word_t b[], word_t result[], int length)
	{
		word_t carry = 1;
		for (int i = 0; i < length; i++)
		{
			w_word_t x = a[i];
			w_word_t y = (b[i] ^ 0xffffffff);
			w_word_t z = x + y + carry;
			carry = (z >> 32);
			result[i] = z & 0xffffffff;
		}
		assert(carry == 1);
	}

	//add two arrays and return carry
	inline static word_t addArrays(const word_t a[],const word_t b[], word_t result[], int length, word_t carry = 0)
	{
		for (int i = 0; i < length; i++)
		{
			w_word_t x = a[i];
			w_word_t y = b[i];
			w_word_t z = x + y + carry;
			carry = (z >> 32);
			result[i] = z & 0xffffffff;
		}
		return carry;
	}
	inline static void propagateCarry(const word_t a[], word_t result[], word_t carry, int length)
	{
		for (int i = 0; i < length; i++)
		{
			w_word_t x = a[i];
			w_word_t z = x + carry;
			carry = (z >> 32);
			result[i] = z & 0xffffffff;
		}
		assert(carry == 0);
	}
	inline static void complementArray(const word_t a[], word_t result[], int length)
	{
		for (int i = 0; i < length; i++)
		{
			result[i] = ~a[i];
		}
	}


	
	const static w_word_t W_WORD_T_MAX = 0xffffffffffffffffl;
	//const w_word_t WORD_T_MAX = 0xffffffffl;
};

#undef N
}