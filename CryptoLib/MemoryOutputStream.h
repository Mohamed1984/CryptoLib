#pragma once
#include "OutputStream.h"
class MemoryOutputStream :
	public OutputStream
{
public:
	MemoryOutputStream(uint8_t* buffer,int size);
	~MemoryOutputStream();

	// Inherited via OutputStream
	virtual void Reset() override;
	virtual int Write(const uint8_t * data, int length) override;

protected:
	uint8_t* buffer;
	int bufferSize;
	int writePointer;

	// Inherited via OutputStream
	virtual bool EOS() override;
};

