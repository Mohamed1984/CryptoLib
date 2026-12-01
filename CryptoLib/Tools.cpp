#include "Tools.h"



Amaan::Tools::Tools()
{
}


Amaan::Tools::~Tools()
{
}


static const char encoding_table[] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H',
'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X',
'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f',
'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n',
'o', 'p', 'q', 'r', 's', 't', 'u', 'v',
'w', 'x', 'y', 'z', '0', '1', '2', '3',
'4', '5', '6', '7', '8', '9', '+', '/' };

void Amaan::Tools::Base64Encode(InputStream & in, OutputStream & out)
{
	int numRead = 0;
	uint8_t bytes[3];
	int chCount = 0;
	while (in.EOS() == false)
	{
		numRead=in.Read(bytes, 3);
		if (numRead < 3)
			break;
		uint8_t outData[4];
		Base64Encode3Chars(bytes, outData);
		out.Write(outData, 4);
		chCount+=4;
		if (chCount == 40)
		{
			uint8_t newLine = '\n';
			out.Write(&newLine, 1);
			chCount = 0;
		}
	}

	uint8_t outData[4];
	if (numRead == 1)//add extra two zero bytes
	{
		bytes[1] = 0;
		bytes[2] = 0;
		Base64Encode3Chars(bytes, outData);
		outData[2] = '=';
		outData[3] = '=';
		out.Write(outData, 4);
	}
	if (numRead == 2)//add extra two zero bytes
	{
		bytes[2] = 0;
		Base64Encode3Chars(bytes, outData);
		outData[3] = '=';
		out.Write(outData, 4);
	}
	
}

//returns the 6-bit value of a Base64 character, -1 for whitespace, -2 for '=' and -3 for invalid characters
static int decodeBase64Char(uint8_t ch)
{
	if (ch >= 'A' && ch <= 'Z')
		return ch - 'A';
	if (ch >= 'a' && ch <= 'z')
		return ch - 'a' + 26;
	if (ch >= '0' && ch <= '9')
		return ch - '0' + 52;
	if (ch == '+')
		return 62;
	if (ch == '/')
		return 63;
	if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n')
		return -1;
	if (ch == '=')
		return -2;
	return -3;
}

void Amaan::Tools::Base64Decode(InputStream & in, OutputStream & out)
{
	uint8_t buffer[1024];
	int quad[4];
	int quadSize = 0;
	int paddingCount = 0;

	int readBytes;
	do
	{
		readBytes = in.Read(buffer, sizeof(buffer));
		for (int i = 0; i < readBytes; i++)
		{
			int value = decodeBase64Char(buffer[i]);
			if (value == -1)//skip white space (line breaks)
				continue;
			if (value == -3)
				throw FormatException(u8"صيغة النص المرمز غير سليمة");
			if (value == -2)//padding
			{
				//padding is only allowed in the last two positions of a group
				if (quadSize < 2)
					throw FormatException(u8"صيغة النص المرمز غير سليمة");
				paddingCount++;
				quad[quadSize++] = 0;
			}
			else
			{
				//no data is allowed after padding
				if (paddingCount > 0)
					throw FormatException(u8"صيغة النص المرمز غير سليمة");
				quad[quadSize++] = value;
			}

			if (quadSize == 4)
			{
				uint8_t bytes[3];
				bytes[0] = (uint8_t)((quad[0] << 2) | (quad[1] >> 4));
				bytes[1] = (uint8_t)(((quad[1] & 0xf) << 4) | (quad[2] >> 2));
				bytes[2] = (uint8_t)(((quad[2] & 0x3) << 6) | quad[3]);
				int count = 3 - paddingCount;
				if (out.Write(bytes, count) != count)
					throw StreamException(u8"حدث خطأ أثناء الكتابة إلى الوجهة");
				quadSize = 0;
				if (paddingCount > 0)
					paddingCount = 3;//marks the end of data
			}
		}
	} while (readBytes > 0);

	if (quadSize != 0)
		throw FormatException(u8"صيغة النص المرمز غير سليمة");
}

void Amaan::Tools::Base64Encode3Chars(uint8_t bytes[], uint8_t outFourChars[])
{
	int c1 = bytes[0] >> 2;
	int c2 = ((bytes[0] & 0b11) << 4) | ((bytes[1] & 0xf0) >> 4);
	int c3 = ((bytes[1] & 0xf) << 2) | (bytes[2] >> 6);
	int c4 = bytes[2] & 0b111111;

	uint8_t dataOut[] = { encoding_table[c1],encoding_table[c2],
		encoding_table[c3],encoding_table[c4] };
	outFourChars[0] = dataOut[0];
	outFourChars[1] = dataOut[1];
	outFourChars[2] = dataOut[2];
	outFourChars[3] = dataOut[3];
}