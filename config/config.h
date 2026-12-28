// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_CALCUBRUTE_CONFIG_H)
#define JK_CALCUBRUTE_CONFIG_H

#include <stdio.h>

#include <volk.h>

constexpr uint32_t DEVICE_VENDOR_AMD   = 0x1002;
constexpr uint32_t DEVICE_VENDOR_INTEL = 0x8086;
constexpr uint32_t DEVICE_VENDOR_NV    = 0x10DE;

extern struct VkPhysicalDeviceCooperativeMatrixFeaturesKHR coopmat_feat;
extern struct VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT coopmat2_feat;
extern struct VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR dev_addr_cmd_feat;
extern struct VkPhysicalDeviceShaderFmaFeaturesKHR fma_feat;
extern struct VkPhysicalDevicePushConstantBankFeaturesNV pc_bank_feat;
extern struct VkPhysicalDeviceShaderSMBuiltinsFeaturesNV sm_feat;

void
emitFeats(FILE* fp, VkPhysicalDevice dev);

void
emitProps(FILE* fp, VkPhysicalDevice dev);

static inline void
emitHeaders(FILE* fp)
{
    fputs("#include <stdint.h>\n", fp);
    fputs("#include <volk.h>\n", fp);
    putc('\n', fp);
    fputs("constexpr uint32_t VENDOR_AMD = 0x1002;\n"
          "constexpr uint32_t VENDOR_INTEL = 0x8086;\n"
          "constexpr uint32_t VENDOR_NV = 0x10DE;\n", fp);
}

static inline void
emitHelpers(FILE* fp)
{
    return;
}

#endif // JK_CALCUREUTE_CONFIG_H

