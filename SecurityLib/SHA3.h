#pragma once
#include "HashGenerator.h"

namespace Amaan {
	class SHA3 :
		public HashGenerator
	{
	protected:
		SHA3(uint8_t* SegmentBuffer);
	public:
		virtual ~SHA3();

		// Inherited via HashGenerator
		virtual void WriteData(uint8_t * data, int length) override;
		virtual void EndData() override;
		virtual void GetHashResult(uint8_t * result) override;
		int GetHashResultCount();

		void Reset() override;

	protected:
		//B is b divided by no. of bits in byte
		//const static int R = 576 / 8;
		//const static int C = 1024 / 8;
		const static int B = 1600 / 8;

		virtual int C() = 0;

		const int R();

		virtual const int d() = 0;// = 512 / 8;

		uint8_t* segment;

	private:
		const static int nr = 24;

		const static int w = 64;

		uint8_t BStr[B];

		int bufferSize;

		void processSegment();

		inline void augmentSlice();

		//step 1 in state array transformation
		inline void step1();
		inline void step2();
		inline void step3();
		inline void step4();
		inline void step5(int ni);

		bool rc(int t);

		inline void leftRotate(uint64_t& value, int shift);
		inline void rightRotate(uint64_t& value, int shift);

		//convert a string to a state array
		inline void ToStateArray(uint8_t* str);

		//convert a state array to a string
		inline void FromStateArray(uint8_t* str);

		uint64_t state[5][5];
	};
}
