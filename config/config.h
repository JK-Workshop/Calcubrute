// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_CALCUBRUTE_CONFIG_H)
#define JK_CALCUBRUTE_CONFIG_H

#include <stdio.h>

#include <volk.h>

#define PUT_FEAT_TEST(VAR, VAL) do {                             \
    fprintf(fp, "constexpr uint32_t HAS_" #VAR " = %u;\n", VAL); \
} while(0)

constexpr uint32_t DEVICE_VENDOR_AMD   = 0x1002;
constexpr uint32_t DEVICE_VENDOR_INTEL = 0x8086;
constexpr uint32_t DEVICE_VENDOR_NV    = 0x10DE;

extern struct VkPhysicalDeviceVulkan11Features vk11_feat;
extern struct VkPhysicalDeviceVulkan12Features vk12_feat;
extern struct VkPhysicalDeviceVulkan13Features vk13_feat;
extern struct VkPhysicalDeviceVulkan14Features vk14_feat;
extern struct VkPhysicalDeviceCooperativeMatrixFeaturesKHR coopmat_feat;
extern struct VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT coopmat2_feat;
extern struct VkPhysicalDeviceCooperativeVectorFeaturesEXT coopvec_feat;
extern struct VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR dev_addr_cmd_feat;
extern struct VkPhysicalDeviceShaderFmaFeaturesKHR fma_feat;
extern struct VkPhysicalDevicePushConstantBankFeaturesNV pc_bank_feat;
extern struct VkPhysicalDeviceShaderSMBuiltinsFeaturesNV sm_feat;
extern struct VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR workgroup_layout_feat;

void
emitFeats(FILE* fp, VkPhysicalDevice dev);

void
emitProps(FILE* fp, VkPhysicalDevice dev);

static inline void
emitHeader(FILE* fp)
{
    fputs("#include <stdint.h>\n", fp);
    fputs("#include <volk.h>\n", fp);
    putc('\n', fp);
    fputs("constexpr uint32_t VENDOR_AMD = 0x1002;\n"
          "constexpr uint32_t VENDOR_INTEL = 0x8086;\n"
          "constexpr uint32_t VENDOR_NV = 0x10DE;\n", fp);
}

/**
 * @brief Helper of emitFooter.
 */
static inline void
emitMemLayouts(FILE* fp)
{
    enum {none, std140, std430, scalar};

    fprintf(fp, "constexpr uint32_t LAYOUT_NONE = %u;\n", none);
    fprintf(fp, "constexpr uint32_t LAYOUT_STD140 = %u;\n", std140);
    fprintf(fp, "constexpr uint32_t LAYOUT_STD430 = %u;\n", std430);
    fprintf(fp, "constexpr uint32_t LAYOUT_SCALAR = %u;\n", scalar);

    uint32_t storage = std430;
    uint32_t uniform = std140;
    uint32_t push_const = std430;
    uint32_t workgroup = none;

    if (workgroup_layout_feat.workgroupMemoryExplicitLayout) {
        workgroup = (workgroup_layout_feat.workgroupMemoryExplicitLayoutScalarBlockLayout
                ? scalar : std430);
    }
    if (vk12_feat.uniformBufferStandardLayout) {
        uniform = std430;
    }
    if (vk12_feat.scalarBlockLayout) {
        storage = scalar;
        uniform = scalar;
        push_const = scalar;
    }

    fprintf(fp, "constexpr uint32_t STORAGE_LAYOUT = %u;\n", storage);
    fprintf(fp, "constexpr uint32_t UNIFORM_LAYOUT = %u;\n", uniform);
    fprintf(fp, "constexpr uint32_t PUSH_CONST_LAYOUT = %u;\n", push_const);
    fprintf(fp, "constexpr uint32_t WORKGROUP_LAYOUT = %u;\n", workgroup);
}

static inline void
emitFooter(FILE* fp)
{
    emitMemLayouts(fp);
}

static inline void
emitHelpers(FILE* fp)
{
    return;
}

#endif // JK_CALCUREUTE_CONFIG_H

