// Author: Frans Nygren and Ossian Franzén

#ifndef FIXED_H
#define FIXED_H

#include <stdint.h>

// Q24.8 F-point arithmetic
#define F_SHIFT 8
#define F_SCALE (1 << F_SHIFT)

// Conversion
#define INT_TO_F(x) ((int32_t)((int32_t)(x) * F_SCALE))
#define F_TO_INT(x) ((int32_t)((x) / F_SCALE))

// Arithmetic
#define F_ADD(x, y) ((int32_t)((x) + (y)))
#define F_SUB(x, y) ((int32_t)((x) - (y)))

#define F_MUL(x, y) ((int32_t)(((int32_t)(x) * (int32_t)(y)) / F_SCALE))

#define F_DIV(x, y) ((int32_t)(((int32_t)(x) * F_SCALE) / (int32_t)(y)))

#endif