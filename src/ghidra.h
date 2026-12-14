/* Helpers that Ghidra's decompiler output uses, so translated code compiles as written. */
#pragma once
#include <stdint.h>
#include <stdbool.h>

/* MIPS "break": the compiler's division-by-zero / overflow checks (0x1c00, 0x1800). A real PS1 stops
 * in the exception handler; this never happens in normal play, so nothing is done. */
#define trap(code) ((void)0)

/* CONCATxy(a, b): a (x bytes) in the high part, b (y bytes) in the low part */
#define CONCAT11(a, b) ((uint16_t)(((uint16_t)(uint8_t)(a) << 8) | (uint8_t)(b)))
#define CONCAT13(a, b) ((uint32_t)(((uint32_t)(uint8_t)(a) << 24) | ((uint32_t)(b) & 0xFFFFFFu)))
#define CONCAT22(a, b) ((uint32_t)(((uint32_t)(uint16_t)(a) << 16) | (uint16_t)(b)))
#define CONCAT31(a, b) ((uint32_t)(((uint32_t)(a) << 8) | (uint8_t)(b)))
/* SUBxy(v, n): y bytes of the x-byte value v, starting at byte n */
#define SUB41(v, n) ((uint8_t)((uint32_t)(v) >> ((n) * 8)))
#define SUB42(v, n) ((uint16_t)((uint32_t)(v) >> ((n) * 8)))
#define ZEXT24(v) ((uint32_t)(uint16_t)(v))
#define SEXT24(v) ((int32_t)(int16_t)(v))
#define CONCAT12(a, b) ((uint32_t)(((uint32_t)(uint8_t)(a) << 16) | (uint16_t)(b)))
