#include <string.h>

#include "config.h"

/*
static inline void
getCoopMatProps(VkPhysicalDevice phys_dev)
{
    int has_coop_mat_KHR  = 0;
    int has_coop_mat_2_NV = 0;
    int has_coop_vec_NV   = 0;

    uint32_t numProps;
    if (hasCoopMat2NV) {
        //VkCooperativeMatrix2PropertiesNV
    }
    struct VkCooperativeMatrixPropertiesKHR coopMatProps[64];
    vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR(p_context->physicalDevices[0], &numProps, nullptr);
    vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR(p_context->physicalDevices[0], &numProps, coopMatProps);
}
*/

/**
 * @brief Emit NVIDIA specific properties.
 * @param fp: pointer to the header file to which they are emitted
 * @param dev: handle to the physical device
 * @param base: pointer to the base property structure
 * @param prev: pointer to previous structure in the extention chain
 */
static void
emitPropsNV(FILE* fp, VkPhysicalDevice dev, VkPhysicalDeviceProperties2* base, void* prev)
{
    /* NVIDIA specific properties */
    struct VkPhysicalDevicePushConstantBankPropertiesNV pc_bank_prop = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_CONSTANT_BANK_PROPERTIES_NV,
        .pNext = prev};
    struct VkPhysicalDeviceShaderSMBuiltinsPropertiesNV sm_prop = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SM_BUILTINS_PROPERTIES_NV,
        .pNext = &pc_bank_prop};

    /* Query properties */
    base->pNext = &sm_prop;
    vkGetPhysicalDeviceProperties2(dev, base);

    /* Emit information of properties based on present features */
    if (pc_bank_feat.pushConstantBank == VK_TRUE) {
        fprintf(fp, "constexpr uint32_t MAX_NUM_PC_BANK = %u;\n", pc_bank_prop.maxComputePushConstantBanks);
        fprintf(fp, "constexpr uint32_t MAX_NUM_PD_BANK = %u;\n", pc_bank_prop.maxComputePushDataBanks);
    }
    if (sm_feat.shaderSMBuiltins == VK_TRUE) {
        fprintf(fp, "constexpr uint32_t NUM_SM = %u;\n", sm_prop.shaderSMCount);
        fprintf(fp, "constexpr uint32_t NUM_SM_SUBGROUPS = %u;\n", sm_prop.shaderWarpsPerSM);
    }
}

/**
 * @brief Emit AMD specific properties.
 * @param fp: pointer to the header file to which they are emitted
 * @param dev: handle to the physical device
 * @param base: pointer to the base property structure
 * @param prev: pointer to previous structure in the extention chain
 */
static void
emitPropsAMD(FILE* fp, VkPhysicalDevice dev, VkPhysicalDeviceProperties2* base, void* prev)
{
    /* AMD specific properties */

    vkGetPhysicalDeviceProperties2(dev, base);
}

/**
 * @brief Emit INTEL specific properties.
 * @param fp: pointer to the header file to which they are emitted
 * @param dev: handle to the physical device
 * @param base: pointer to the base property structure
 * @param prev: pointer to previous structure in the extention chain
 */
static void
emitPropsINTEL(FILE* fp, VkPhysicalDevice dev, VkPhysicalDeviceProperties2* base, void* prev)
{
    /* INTEL specific properties */

    vkGetPhysicalDeviceProperties2(dev, base);
}

/**
 * @brief Emit ARM specific properties.
 * @param fp: pointer to the header file to which they are emitted
 * @param dev: handle to the physical device
 * @param base: pointer to the base property structure
 * @param prev: pointer to previous structure in the extention chain
 */
static void
emitPropsARM(FILE* fp, VkPhysicalDevice dev, VkPhysicalDeviceProperties2* base, void* prev)
{
    /* ARM specific properties */

    vkGetPhysicalDeviceProperties2(dev, base);
}

void
emitProps(FILE* fp, VkPhysicalDevice dev)
{
    /* Query Vulkan1.0 properties */
    struct VkPhysicalDeviceProperties2 base = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,
        .pNext = nullptr};
    vkGetPhysicalDeviceProperties2(dev, &base);

    /* Emit basic properties */
    fprintf(fp, "constexpr uint32_t VENDOR_ID = %u;\n", base.properties.vendorID);
    fprintf(fp, "constexpr uint32_t API_VER = %u;\n", base.properties.apiVersion);
    fprintf(fp, "constexpr uint32_t DRI_VER = %u;\n", base.properties.driverVersion);
    fprintf(fp, "constexpr char DEV_NAME[%zu] = \"%s\";\n",
        strlen(base.properties.deviceName), base.properties.deviceName);
    fprintf(fp, "constexpr uint32_t MAX_UNIFORM_MEM_SZ = %u;\n",
        base.properties.limits.maxUniformBufferRange);
    fprintf(fp, "constexpr uint32_t MAX_STORAGE_MEM_SZ = %u;\n",
        base.properties.limits.maxStorageBufferRange);
    fprintf(fp, "constexpr uint32_t MAX_PUSH_CONST_MEM_SZ = %u;\n",
        base.properties.limits.maxPushConstantsSize);
    fprintf(fp, "constexpr uint32_t MAX_WORKGROUP_MEM_SZ = %u;\n",
        base.properties.limits.maxComputeSharedMemorySize);
    fprintf(fp, "constexpr uint32_t MAX_NUM_WORKGROUPS[3] = {%u, %u, %u};\n",
        base.properties.limits.maxComputeWorkGroupCount[0],
        base.properties.limits.maxComputeWorkGroupCount[1],
        base.properties.limits.maxComputeWorkGroupCount[2]);
    fprintf(fp, "constexpr uint32_t MAX_WORKGROUP_INVOCATIONS = %u;\n",
        base.properties.limits.maxComputeWorkGroupInvocations);
    fprintf(fp, "constexpr uint32_t MAX_WORKGROUP_SZ[3] = {%u, %u, %u};\n",
        base.properties.limits.maxComputeWorkGroupSize[0],
        base.properties.limits.maxComputeWorkGroupSize[1],
        base.properties.limits.maxComputeWorkGroupSize[2]);

    /* Query Vulkan1.0+ and vendor specific properties */
    struct VkPhysicalDeviceVulkan11Properties vk11_prop = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_PROPERTIES,
        .pNext = nullptr};
    struct VkPhysicalDeviceVulkan12Properties vk12_prop = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_PROPERTIES,
        .pNext = &vk11_prop};
    struct VkPhysicalDeviceVulkan13Properties vk13_prop = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_PROPERTIES,
        .pNext = &vk12_prop};
    struct VkPhysicalDeviceVulkan14Properties vk14_prop = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_PROPERTIES,
        .pNext = &vk13_prop};

    switch (base.properties.vendorID) {
    case DEVICE_VENDOR_AMD:
        emitPropsAMD(fp, dev, &base, &vk14_prop);
        break;
    case DEVICE_VENDOR_INTEL:
        emitPropsINTEL(fp, dev, &base, &vk14_prop);
        break;
    case DEVICE_VENDOR_NV:
        emitPropsNV(fp, dev, &base, &vk14_prop);
        break;
    default:
        base.pNext = &vk14_prop;
        vkGetPhysicalDeviceProperties2(dev, &base);
    }

    /* VK_VERSION_1_1 */
    fprintf(fp, "constexpr uint32_t MAX_MALLOC_SZ = %llu;\n", vk11_prop.maxMemoryAllocationSize);
    /* VK_VERSION_1_2 */
    fprintf(fp, "constexpr const char* DRI_INFO = \"%s\"\n", vk12_prop.driverInfo);
    fprintf(fp, "constexpr uint64_t MAX_TIMELINE_SEM_VAL_DIFF = %llu;\n",
        vk12_prop.maxTimelineSemaphoreValueDifference);
    PUT_FEAT_TEST(SIGNED_ZERO_INF_NAN_PRESERVE_F16, vk12_prop.shaderSignedZeroInfNanPreserveFloat16);
    PUT_FEAT_TEST(SIGNED_ZERO_INF_NAN_PRESERVE_F32, vk12_prop.shaderSignedZeroInfNanPreserveFloat32);
    PUT_FEAT_TEST(SIGNED_ZERO_INF_NAN_PRESERVE_F64, vk12_prop.shaderSignedZeroInfNanPreserveFloat64);
    PUT_FEAT_TEST(DENORM_PRESERVE_F16, vk12_prop.shaderDenormPreserveFloat16);
    PUT_FEAT_TEST(DENORM_PRESERVE_F32, vk12_prop.shaderDenormPreserveFloat32);
    PUT_FEAT_TEST(DENORM_PRESERVE_F64, vk12_prop.shaderDenormPreserveFloat64);
    PUT_FEAT_TEST(DENORM_FLUSH_TO_ZERO_F16, vk12_prop.shaderDenormFlushToZeroFloat16);
    PUT_FEAT_TEST(DENORM_FLUSH_TO_ZERO_F32, vk12_prop.shaderDenormFlushToZeroFloat32);
    PUT_FEAT_TEST(DENORM_FLUSH_TO_ZERO_F64, vk12_prop.shaderDenormFlushToZeroFloat64);
    PUT_FEAT_TEST(RTE_F16, vk12_prop.shaderRoundingModeRTEFloat16);
    PUT_FEAT_TEST(RTE_F32, vk12_prop.shaderRoundingModeRTEFloat32);
    PUT_FEAT_TEST(RTE_F64, vk12_prop.shaderRoundingModeRTEFloat64);
    PUT_FEAT_TEST(RTZ_F16, vk12_prop.shaderRoundingModeRTZFloat16);
    PUT_FEAT_TEST(RTZ_F32, vk12_prop.shaderRoundingModeRTZFloat32);
    PUT_FEAT_TEST(RTZ_F64, vk12_prop.shaderRoundingModeRTZFloat64);
    /* VK_VERSION_1_3 */
    fprintf(fp, "constexpr uint32_t MIN_SUBGROUP_INVOCATIONS = %u;\n", vk13_prop.minSubgroupSize);
    fprintf(fp, "constexpr uint32_t MAX_SUBGROUP_INVOCATIONS = %u;\n", vk13_prop.maxSubgroupSize);
    fprintf(fp, "constexpr uint32_t MAX_WORKGROUP_SUBGROUPS = %u;\n", vk13_prop.maxComputeWorkgroupSubgroups);
    // TODO: reject if compute shader does not support subgroup size control
    // TODO: properites of inline uniform block
    PUT_FEAT_TEST(U8_DOT_PROD, vk13_prop.integerDotProduct8BitUnsignedAccelerated);
    PUT_FEAT_TEST(I8_DOT_PROD, vk13_prop.integerDotProduct8BitSignedAccelerated);
    PUT_FEAT_TEST(UI8_DOT_PROD, vk13_prop.integerDotProduct8BitMixedSignednessAccelerated);
    PUT_FEAT_TEST(U8X4_DOT_PROD, vk13_prop.integerDotProduct4x8BitPackedUnsignedAccelerated);
    PUT_FEAT_TEST(I8X4_DOT_PROD, vk13_prop.integerDotProduct4x8BitPackedSignedAccelerated);
    PUT_FEAT_TEST(UI8X4_DOT_PROD, vk13_prop.integerDotProduct4x8BitPackedMixedSignednessAccelerated);
    PUT_FEAT_TEST(U16_DOT_PROD, vk13_prop.integerDotProduct16BitUnsignedAccelerated);
    PUT_FEAT_TEST(I16_DOT_PROD, vk13_prop.integerDotProduct16BitSignedAccelerated);
    PUT_FEAT_TEST(UI16_DOT_PROD, vk13_prop.integerDotProduct16BitMixedSignednessAccelerated);
    PUT_FEAT_TEST(U32_DOT_PROD, vk13_prop.integerDotProduct32BitUnsignedAccelerated);
    PUT_FEAT_TEST(I32_DOT_PROD, vk13_prop.integerDotProduct32BitSignedAccelerated);
    PUT_FEAT_TEST(UI32_DOT_PROD, vk13_prop.integerDotProduct32BitMixedSignednessAccelerated);
    PUT_FEAT_TEST(U64_DOT_PROD, vk13_prop.integerDotProduct64BitUnsignedAccelerated);
    PUT_FEAT_TEST(I64_DOT_PROD, vk13_prop.integerDotProduct64BitSignedAccelerated);
    PUT_FEAT_TEST(UI64_DOT_PROD, vk13_prop.integerDotProduct64BitMixedSignednessAccelerated);
    PUT_FEAT_TEST(U8_DOT_PROD_ACCUM_SAT, vk13_prop.integerDotProductAccumulatingSaturating8BitUnsignedAccelerated);
    PUT_FEAT_TEST(I8_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating8BitSignedAccelerated);
    PUT_FEAT_TEST(UI8_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating8BitMixedSignednessAccelerated);
    PUT_FEAT_TEST(U8X4_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating4x8BitPackedUnsignedAccelerated);
    PUT_FEAT_TEST(I8X4_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating4x8BitPackedSignedAccelerated);
    PUT_FEAT_TEST(UI8X4_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating4x8BitPackedMixedSignednessAccelerated);
    PUT_FEAT_TEST(U16_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating16BitUnsignedAccelerated);
    PUT_FEAT_TEST(I16_DOT_PROD_ACCUM_SAT, vk13_prop.integerDotProductAccumulatingSaturating16BitSignedAccelerated);
    PUT_FEAT_TEST(UI16_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating16BitMixedSignednessAccelerated);
    PUT_FEAT_TEST(U32_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating32BitUnsignedAccelerated);
    PUT_FEAT_TEST(I32_DOT_PROD_ACCUM_SAT, vk13_prop.integerDotProductAccumulatingSaturating32BitSignedAccelerated);
    PUT_FEAT_TEST(UI32_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating32BitMixedSignednessAccelerated);
    PUT_FEAT_TEST(U64_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating64BitUnsignedAccelerated);
    PUT_FEAT_TEST(I64_DOT_PROD_ACCUM_SAT, vk13_prop.integerDotProductAccumulatingSaturating64BitSignedAccelerated);
    PUT_FEAT_TEST(UI64_DOT_PROD_ACCUM_SAT,
        vk13_prop.integerDotProductAccumulatingSaturating64BitMixedSignednessAccelerated);
    fprintf(fp, "constexpr uint64_t MAX_BUF_SZ = %llu;\n", vk13_prop.maxBufferSize);
    /* VK_VERSION_1_4 */
}

