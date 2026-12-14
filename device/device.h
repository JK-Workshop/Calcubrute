// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_CALCUBRUTE_FEATURES_H)
#define JK_CALCUBRUTE_FEATURES_H

#include <stdio.h>

#include <volk/volk.h>

constexpr uint32_t DEVICE_VENDOR_AMD   = 0x1002;
constexpr uint32_t DEVICE_VENDOR_INTEL = 0x8086;
constexpr uint32_t DEVICE_VENDOR_NV    = 0x10DE;

void
emitProperties(FILE* fp, VkPhysicalDevice phys_dev);

#endif // JK_CALCUREUTE_FEATURES_H

