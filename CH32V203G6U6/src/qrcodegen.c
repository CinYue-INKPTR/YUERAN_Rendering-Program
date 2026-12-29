/*
 * QR Code generator library (C)
 *
 * Copyright (c) Project Nayuki. (MIT License)
 * https://www.nayuki.io/page/qr-code-generator-library
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 * - The above copyright notice and this permission notice shall be included in
 *   all copies or substantial portions of the Software.
 * - The Software is provided "as is", without warranty of any kind, express or
 *   implied, including but not limited to the warranties of merchantability,
 *   fitness for a particular purpose and noninfringement. In no event shall the
 *   authors or copyright holders be liable for any claim, damages or other
 *   liability, whether in an action of contract, tort or otherwise, arising from,
 *   out of or in connection with the Software or the use or other dealings in the
 *   Software.
 *
 * ---------------------------------------------------------------------------
 * Modified for the YUERAN project, 2026:
 * - Fixed QR Version 3 / ECC M / 29x29 configuration.
 * - Encoded the 32-byte QRcode_DATA as 52 Base32 alphanumeric characters.
 * - Rendered the QR code into MidFRAME[8][128] with a 4-module quiet zone.
 * ---------------------------------------------------------------------------
 */


#include "qrcodegen.h"


#define qrcodegen_SIZE              29
#define qrcodegen_BUFFER_LEN        ((((qrcodegen_SIZE) * (qrcodegen_SIZE)) + 7) / 8 + 1)

#define QRCODE_QUIET_ZONE           4
#define QRCODE_TOTAL_SIZE           (qrcodegen_SIZE + QRCODE_QUIET_ZONE * 2)
#define QRCODE_OFFSET_X             0
#define QRCODE_OFFSET_Y             0
#define QRCODE_PIXEL_DARK           0
#define QRCODE_PIXEL_LIGHT          1

#define QRCODEGEN_RAW_CODEWORDS     70
#define QRCODEGEN_DATA_CODEWORDS    44
#define QRCODEGEN_ECC_CODEWORDS     26

#define PENALTY_N1                  3
#define PENALTY_N2                  3
#define PENALTY_N3                  40
#define PENALTY_N4                  10


uint8_t QRcode_DATA[32];



/*---- Basic bit and module helpers ----*/

// Returns true iff the i'th bit of x is set to 1. Requires x >= 0 and 0 <= i <= 14.
static bool getBit(int x, int i) {
	return ((x >> i) & 1) != 0;
}


// Returns the color of the module at the given coordinates, which must be in bounds.
static bool getModuleBounded(const uint8_t qrcode[], int x, int y) {
	int qrsize = qrcode[0];
	int index = y * qrsize + x;
	return getBit(qrcode[(index >> 3) + 1], index & 7);
}


// Sets the color of the module at the given coordinates, which must be in bounds.
static void setModuleBounded(uint8_t qrcode[], int x, int y, bool isDark) {
	int qrsize = qrcode[0];
	int index = y * qrsize + x;
	int bitIndex = index & 7;
	int byteIndex = (index >> 3) + 1;
	if (isDark)
		qrcode[byteIndex] |= 1 << bitIndex;
	else
		qrcode[byteIndex] &= (1 << bitIndex) ^ 0xFF;
}


// Sets the color of the module at the given coordinates, doing nothing if out of bounds.
static void setModuleUnbounded(uint8_t qrcode[], int x, int y, bool isDark) {
	int qrsize = qrcode[0];
	if (0 <= x && x < qrsize && 0 <= y && y < qrsize)
		setModuleBounded(qrcode, x, y, isDark);
}


// Sets every module in the range [left : left + width] * [top : top + height] to dark.
static void fillRectangle(int left, int top, int width, int height, uint8_t qrcode[]) {
	for (int dy = 0; dy < height; dy++) {
		for (int dx = 0; dx < width; dx++)
			setModuleBounded(qrcode, left + dx, top + dy, true);
	}
}


// Appends the given number of low-order bits of the given value to the given byte-based
// bit buffer, increasing the bit length.
static void appendBitsToBuffer(unsigned int val, int numBits, uint8_t buffer[], int *bitLen) {
	for (int i = numBits - 1; i >= 0; i--, (*bitLen)++)
		buffer[*bitLen >> 3] |= ((val >> i) & 1) << (7 - (*bitLen & 7));
}



/*---- Function module drawing ----*/

// Clears the QR Code grid with light modules, then marks every function module as dark.
// Fixed Version 3 has only one alignment pattern, centered at (22, 22).
static void initializeFunctionModules(uint8_t qrcode[]) {
	memset(qrcode, 0, (size_t)qrcodegen_BUFFER_LEN * sizeof(qrcode[0]));
	qrcode[0] = (uint8_t)qrcodegen_SIZE;

	// Timing patterns
	fillRectangle(6, 0, 1, qrcodegen_SIZE, qrcode);
	fillRectangle(0, 6, qrcodegen_SIZE, 1, qrcode);

	// Three finder patterns and format bits
	fillRectangle(0, 0, 9, 9, qrcode);
	fillRectangle(qrcodegen_SIZE - 8, 0, 8, 9, qrcode);
	fillRectangle(0, qrcodegen_SIZE - 8, 9, 8, qrcode);

	// Alignment pattern
	fillRectangle(20, 20, 5, 5, qrcode);
}


// Draws light function modules and the dark center of the alignment pattern.
// This does not draw the format bits.
static void drawLightFunctionModules(uint8_t qrcode[]) {
	// Timing patterns
	for (int i = 7; i < qrcodegen_SIZE - 7; i += 2) {
		setModuleBounded(qrcode, 6, i, false);
		setModuleBounded(qrcode, i, 6, false);
	}

	// Three finder patterns
	for (int dy = -4; dy <= 4; dy++) {
		for (int dx = -4; dx <= 4; dx++) {
			int adx = dx < 0 ? -dx : dx;
			int ady = dy < 0 ? -dy : dy;
			int dist = adx > ady ? adx : ady;
			if (dist == 2 || dist == 4) {
				setModuleUnbounded(qrcode, 3 + dx, 3 + dy, false);
				setModuleUnbounded(qrcode, qrcodegen_SIZE - 4 + dx, 3 + dy, false);
				setModuleUnbounded(qrcode, 3 + dx, qrcodegen_SIZE - 4 + dy, false);
			}
		}
	}

	// Alignment pattern centered at (22, 22)
	for (int dy = -1; dy <= 1; dy++) {
		for (int dx = -1; dx <= 1; dx++)
			setModuleBounded(qrcode, 22 + dx, 22 + dy, dx == 0 && dy == 0);
	}
}


// Draws two copies of the format bits for ECC level M and the given mask.
static void drawFormatBits(int mask, uint8_t qrcode[]) {
	// ECC level M maps to format value 0 (binary 00)
	int data = mask;
	int rem = data;
	for (int i = 0; i < 10; i++)
		rem = (rem << 1) ^ ((rem >> 9) * 0x537);
	int bits = (data << 10 | rem) ^ 0x5412;

	// First copy
	for (int i = 0; i <= 5; i++)
		setModuleBounded(qrcode, 8, i, getBit(bits, i));
	setModuleBounded(qrcode, 8, 7, getBit(bits, 6));
	setModuleBounded(qrcode, 8, 8, getBit(bits, 7));
	setModuleBounded(qrcode, 7, 8, getBit(bits, 8));
	for (int i = 9; i < 15; i++)
		setModuleBounded(qrcode, 14 - i, 8, getBit(bits, i));

	// Second copy
	for (int i = 0; i < 8; i++)
		setModuleBounded(qrcode, qrcodegen_SIZE - 1 - i, 8, getBit(bits, i));
	for (int i = 8; i < 15; i++)
		setModuleBounded(qrcode, 8, qrcodegen_SIZE - 15 + i, getBit(bits, i));
	setModuleBounded(qrcode, 8, qrcodegen_SIZE - 8, true);  // Always dark
}



/*---- Reed-Solomon ECC generation ----*/

// Returns the product of the two given field elements modulo GF(2^8/0x11D).
static uint8_t reedSolomonMultiply(uint8_t x, uint8_t y) {
	// Russian peasant multiplication
	uint8_t z = 0;
	for (int i = 7; i >= 0; i--) {
		z = (uint8_t)((z << 1) ^ ((z >> 7) * 0x11D));
		z ^= ((y >> i) & 1) * x;
	}
	return z;
}


// Computes a Reed-Solomon ECC generator polynomial for the given degree.
static void reedSolomonComputeDivisor(int degree, uint8_t result[]) {
	memset(result, 0, (size_t)degree * sizeof(result[0]));
	result[degree - 1] = 1;

	uint8_t root = 1;
	for (int i = 0; i < degree; i++) {
		for (int j = 0; j < degree; j++) {
			result[j] = reedSolomonMultiply(result[j], root);
			if (j + 1 < degree)
				result[j] ^= result[j + 1];
		}
		root = reedSolomonMultiply(root, 0x02);
	}
}


// Computes the Reed-Solomon error correction codewords for the given data and generator polynomial.
static void reedSolomonComputeRemainder(const uint8_t data[], int dataLen,
		const uint8_t generator[], int degree, uint8_t result[]) {
	memset(result, 0, (size_t)degree * sizeof(result[0]));
	for (int i = 0; i < dataLen; i++) {
		uint8_t factor = data[i] ^ result[0];
		memmove(&result[0], &result[1], (size_t)(degree - 1) * sizeof(result[0]));
		result[degree - 1] = 0;
		for (int j = 0; j < degree; j++)
			result[j] ^= reedSolomonMultiply(generator[j], factor);
	}
}


// Appends ECC bytes to the single data block.
// Version 3 M uses 1 block with 44 data codewords and 26 ECC codewords.
static void addEcc(const uint8_t data[], uint8_t result[]) {
	uint8_t rsdiv[QRCODEGEN_ECC_CODEWORDS];

	reedSolomonComputeDivisor(QRCODEGEN_ECC_CODEWORDS, rsdiv);
	for (int i = 0; i < QRCODEGEN_DATA_CODEWORDS; i++)
		result[i] = data[i];
	reedSolomonComputeRemainder(data, QRCODEGEN_DATA_CODEWORDS, rsdiv, QRCODEGEN_ECC_CODEWORDS, &result[QRCODEGEN_DATA_CODEWORDS]);
}



/*---- Data module drawing and masking ----*/

// Draws the raw codewords (including data and ECC) onto the given QR Code.
static void drawCodewords(const uint8_t data[], int dataLen, uint8_t qrcode[]) {
	int qrsize = qrcode[0];
	int i = 0;
	for (int right = qrsize - 1; right >= 1; right -= 2) {
		if (right == 6)
			right = 5;
		for (int vert = 0; vert < qrsize; vert++) {
			for (int j = 0; j < 2; j++) {
				int x = right - j;
				bool upward = ((right + 1) & 2) == 0;
				int y = upward ? qrsize - 1 - vert : vert;
				if (!getModuleBounded(qrcode, x, y) && i < dataLen * 8) {
					bool dark = getBit(data[i >> 3], 7 - (i & 7));
					setModuleBounded(qrcode, x, y, dark);
					i++;
				}
			}
		}
	}
}


// XORs the codeword modules in the QR Code with the given mask pattern.
static void applyMask(const uint8_t functionModules[], uint8_t qrcode[], int mask) {
	for (int y = 0; y < qrcodegen_SIZE; y++) {
		for (int x = 0; x < qrcodegen_SIZE; x++) {
			if (getModuleBounded(functionModules, x, y))
				continue;
			bool invert;
			switch (mask) {
				case 0:  invert = (x + y) % 2 == 0;                    break;
				case 1:  invert = y % 2 == 0;                          break;
				case 2:  invert = x % 3 == 0;                          break;
				case 3:  invert = (x + y) % 3 == 0;                    break;
				case 4:  invert = (x / 3 + y / 2) % 2 == 0;            break;
				case 5:  invert = x * y % 2 + x * y % 3 == 0;          break;
				case 6:  invert = (x * y % 2 + x * y % 3) % 2 == 0;    break;
				case 7:  invert = ((x + y) % 2 + x * y % 3) % 2 == 0;  break;
				default: invert = false;                               break;
			}
			bool val = getModuleBounded(qrcode, x, y);
			setModuleBounded(qrcode, x, y, val ^ invert);
		}
	}
}


static int finderPenaltyCountPatterns(const int runHistory[7]);
static int finderPenaltyTerminateAndCount(bool currentRunColor, int currentRunLength, int runHistory[7]);
static void finderPenaltyAddHistory(int currentRunLength, int runHistory[7]);


// Calculates the penalty score used for automatic mask selection.
static long getPenaltyScore(const uint8_t qrcode[]) {
	long result = 0;

	// Adjacent modules in row having same color, and finder-like patterns
	for (int y = 0; y < qrcodegen_SIZE; y++) {
		bool runColor = false;
		int runX = 0;
		int runHistory[7] = {0};
		for (int x = 0; x < qrcodegen_SIZE; x++) {
			if (getModuleBounded(qrcode, x, y) == runColor) {
				runX++;
				if (runX == 5)
					result += PENALTY_N1;
				else if (runX > 5)
					result++;
			} else {
				finderPenaltyAddHistory(runX, runHistory);
				if (!runColor)
					result += finderPenaltyCountPatterns(runHistory) * PENALTY_N3;
				runColor = getModuleBounded(qrcode, x, y);
				runX = 1;
			}
		}
		result += finderPenaltyTerminateAndCount(runColor, runX, runHistory) * PENALTY_N3;
	}

	// Adjacent modules in column having same color, and finder-like patterns
	for (int x = 0; x < qrcodegen_SIZE; x++) {
		bool runColor = false;
		int runY = 0;
		int runHistory[7] = {0};
		for (int y = 0; y < qrcodegen_SIZE; y++) {
			if (getModuleBounded(qrcode, x, y) == runColor) {
				runY++;
				if (runY == 5)
					result += PENALTY_N1;
				else if (runY > 5)
					result++;
			} else {
				finderPenaltyAddHistory(runY, runHistory);
				if (!runColor)
					result += finderPenaltyCountPatterns(runHistory) * PENALTY_N3;
				runColor = getModuleBounded(qrcode, x, y);
				runY = 1;
			}
		}
		result += finderPenaltyTerminateAndCount(runColor, runY, runHistory) * PENALTY_N3;
	}

	// 2*2 blocks of modules having same color
	for (int y = 0; y < qrcodegen_SIZE - 1; y++) {
		for (int x = 0; x < qrcodegen_SIZE - 1; x++) {
			bool color = getModuleBounded(qrcode, x, y);
			if (color == getModuleBounded(qrcode, x + 1, y) &&
			    color == getModuleBounded(qrcode, x, y + 1) &&
			    color == getModuleBounded(qrcode, x + 1, y + 1))
				result += PENALTY_N2;
		}
	}

	// Balance of dark and light modules
	int dark = 0;
	for (int y = 0; y < qrcodegen_SIZE; y++) {
		for (int x = 0; x < qrcodegen_SIZE; x++) {
			if (getModuleBounded(qrcode, x, y))
				dark++;
		}
	}
	int total = qrcodegen_SIZE * qrcodegen_SIZE;
	long diff = dark * 20L - total * 10L;
	if (diff < 0)
		diff = -diff;
	int k = (int)((diff + total - 1) / total) - 1;
	result += k * PENALTY_N4;
	return result;
}


// Can only be called immediately after a light run is added; returns 0, 1, or 2.
static int finderPenaltyCountPatterns(const int runHistory[7]) {
	int n = runHistory[1];
	bool core = n > 0 && runHistory[2] == n && runHistory[3] == n * 3 && runHistory[4] == n && runHistory[5] == n;
	return (core && runHistory[0] >= n * 4 && runHistory[6] >= n ? 1 : 0)
	     + (core && runHistory[6] >= n * 4 && runHistory[0] >= n ? 1 : 0);
}


// Must be called at the end of a row or column of modules.
static int finderPenaltyTerminateAndCount(bool currentRunColor, int currentRunLength, int runHistory[7]) {
	if (currentRunColor) {
		finderPenaltyAddHistory(currentRunLength, runHistory);
		currentRunLength = 0;
	}
	currentRunLength += qrcodegen_SIZE;
	finderPenaltyAddHistory(currentRunLength, runHistory);
	return finderPenaltyCountPatterns(runHistory);
}


// Pushes the given value to the front and drops the last value.
static void finderPenaltyAddHistory(int currentRunLength, int runHistory[7]) {
	if (runHistory[0] == 0)
		currentRunLength += qrcodegen_SIZE;
	memmove(&runHistory[1], &runHistory[0], 6 * sizeof(runHistory[0]));
	runHistory[0] = currentRunLength;
}



// Gets the QR alphanumeric value of the index'th Base32 character of the 32-byte data.
// Base32 value 0..25 maps to 'A'..'Z' (QR value 10..35), 26..31 maps to '2'..'7' (QR value 2..7).
static int base32GetValue(const uint8_t data[], int index) {
	int value = 0;
	for (int i = 0; i < 5; i++) {
		int bitPos = index * 5 + i;
		value <<= 1;
		if (bitPos < 256 && (data[bitPos >> 3] & (0x80 >> (bitPos & 7))))
			value |= 1;
	}
	if (value < 26)
		return 10 + value;
	return 2 + (value - 26);
}



/*---- Public functions ----*/

static void qrcodegen_encodeBinary(const uint8_t data[32], uint8_t qrcode[]) {
	uint8_t dataCodewords[QRCODEGEN_DATA_CODEWORDS] = {0};
	uint8_t rawCodewords[QRCODEGEN_RAW_CODEWORDS];
	uint8_t functionModules[qrcodegen_BUFFER_LEN];
	int bitLen = 0;

	// Alphanumeric mode indicator, 9-bit character count (52 Base32 chars) and 26 pairs
	appendBitsToBuffer(0x2, 4, dataCodewords, &bitLen);
	appendBitsToBuffer(52, 9, dataCodewords, &bitLen);
	for (int i = 0; i < 52; i += 2) {
		int first = base32GetValue(data, i);
		appendBitsToBuffer(first * 45 + base32GetValue(data, i + 1), 11, dataCodewords, &bitLen);
	}
	appendBitsToBuffer(0, 4, dataCodewords, &bitLen);
	appendBitsToBuffer(0, (8 - bitLen % 8) % 8, dataCodewords, &bitLen);
	for (uint8_t padByte = 0xEC; bitLen < QRCODEGEN_DATA_CODEWORDS * 8; padByte ^= 0xEC ^ 0x11)
		appendBitsToBuffer(padByte, 8, dataCodewords, &bitLen);

	addEcc(dataCodewords, rawCodewords);

	initializeFunctionModules(qrcode);
	drawCodewords(rawCodewords, QRCODEGEN_RAW_CODEWORDS, qrcode);
	drawLightFunctionModules(qrcode);
	initializeFunctionModules(functionModules);

	int bestMask = 0;
	long minPenalty = -1;
	for (int mask = 0; mask < 8; mask++) {
		applyMask(functionModules, qrcode, mask);
		drawFormatBits(mask, qrcode);
		long penalty = getPenaltyScore(qrcode);
		if (minPenalty < 0 || penalty < minPenalty) {
			minPenalty = penalty;
			bestMask = mask;
		}
		applyMask(functionModules, qrcode, mask);
	}
	applyMask(functionModules, qrcode, bestMask);
	drawFormatBits(bestMask, qrcode);
}


void QR_Code(void) {
	uint8_t qrcode[qrcodegen_BUFFER_LEN];
	uint8_t page, mask, value;

	qrcodegen_encodeBinary(QRcode_DATA, qrcode);

	for (int y = 0; y < QRCODE_TOTAL_SIZE; y++) {
		page = (uint8_t)((QRCODE_OFFSET_Y + y) >> 3);
		mask = (uint8_t)(1 << ((QRCODE_OFFSET_Y + y) & 7));

		for (int x = 0; x < QRCODE_TOTAL_SIZE; x++) {
			int px = QRCODE_OFFSET_X + x;
			value = QRCODE_PIXEL_LIGHT;

			if (x >= QRCODE_QUIET_ZONE && x < QRCODE_QUIET_ZONE + qrcodegen_SIZE &&
			    y >= QRCODE_QUIET_ZONE && y < QRCODE_QUIET_ZONE + qrcodegen_SIZE) {
				if (getModuleBounded(qrcode, x - QRCODE_QUIET_ZONE, y - QRCODE_QUIET_ZONE))
					value = QRCODE_PIXEL_DARK;
			}

			if (value)
				MidFRAME[page][px] |= mask;
			else
				MidFRAME[page][px] &= (uint8_t)~mask;
		}
	}
}
