#pragma once

#include "HashGenerator.h"

namespace Amaan {
	class SHA1_160 :HashGenerator
	{
	public:
		SHA1_160();
		virtual ~SHA1_160();

		virtual void WriteData(uint8_t * data, int length) override;
		virtual void EndData() override;
		virtual void GetHashResult(uint8_t * result) override;
		int GetHashResultCount();

		void Reset() override;
	protected:

		//number of hash bytes
		static const int L = 160 / 8;
		static const int BlockLength = 512 / 8;

		int segmentSize;
		uint8_t Block[BlockLength];
		uint32_t A, B, C, D, E;

		//160-bit hash result
		uint32_t AR, BR, CR, DR, ER;

		void augmentSegment();
		void processSegment();

		inline void leftRotate(uint32_t & value, int shift);
		inline void rightRotate(uint32_t & value, int shift);

		inline uint32_t f1(uint32_t B, uint32_t C, uint32_t D);
		inline uint32_t f2(uint32_t B, uint32_t C, uint32_t D);
		inline uint32_t f3(uint32_t B, uint32_t C, uint32_t D);
		inline uint32_t f4(uint32_t B, uint32_t C, uint32_t D);

	};
}
