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

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "YUERAN_Define.h"


extern uint8_t QRcode_DATA[32];


#ifdef __cplusplus
extern "C" {
#endif


/* 
 * Encodes QRcode_DATA as 52 Base32 uppercase characters in QR alphanumeric mode,
 * generating a Version 3 (29 x 29), ECC M QR Code, then renders it (with a
 * 4-module light quiet zone) into MidFRAME[8][128] starting from the top-left corner (0, 0).
 */
void QR_Code(void);


#ifdef __cplusplus
}
#endif
