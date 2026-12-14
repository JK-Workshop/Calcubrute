// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_CALCUBRUTE_FEATURES_H)
#define JK_CALCUBRUTE_FEATURES_H

#include <stdio.h>

#include <volk.h>

constexpr uint32_t DEVICE_VENDOR_AMD   = 0x1002;
constexpr uint32_t DEVICE_VENDOR_INTEL = 0x8086;
constexpr uint32_t DEVICE_VENDOR_NV    = 0x10DE;

extern struct VkPhysicalDevicePushConstantBankFeaturesNV pc_bank_feat;
extern struct VkPhysicalDeviceShaderSMBuiltinsFeaturesNV sm_feat;

void
queryFeatures(VkPhysicalDevice dev);

void
emitProperties(FILE* fp, VkPhysicalDevice dev);

#endif // JK_CALCUREUTE_FEATURES_H

