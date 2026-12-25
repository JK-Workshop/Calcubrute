// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_CALCUBRUTE_COMMON_H)
#define JK_CALCUBRUTE_COMMON_H

#include <stdint.h>

#include <immintrin.h>

#include <volk.h>

#include <calcubrute/__device.h>

typedef _Float16 float16_t;
typedef __bf16   bfloat16_t;

constexpr uint32_t CCB_MAX_ERRMSG_LEN = 1024;

extern char ccb_errmsg[CCB_MAX_ERRMSG_LEN];

#endif // JK_CALCUBRUTE_COMMON_H
