#pragma once
#include "InputStream.h"
class MemoryInputStream :
	public InputStream
{
public:
	MemoryInputStream(uint8_t* data,int size);
	~MemoryInputStream();

	// Inherited via InputStream
	virtual void Reset() override;
	virtual int Read(uint8_t * data, int len) override;

private:
	uint8_t* buffer;
	int bufferSize;
	int readPointer;

	// Inherited via InputStream
	virtual bool EOS() override;
};

