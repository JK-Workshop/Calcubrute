#include "config.h"

struct VkPhysicalDeviceVulkan11Features vk11_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES,
    .pNext = nullptr};
struct VkPhysicalDeviceVulkan12Features vk12_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
    .pNext = &vk11_feat};
struct VkPhysicalDeviceVulkan13Features vk13_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
    .pNext = &vk12_feat};
struct VkPhysicalDeviceVulkan14Features vk14_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES,
    .pNext = &vk13_feat};
struct VkPhysicalDeviceCooperativeMatrixFeaturesKHR coopmat_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_KHR,
    .pNext = &vk14_feat};
struct VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT coopmat2_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_MAINTENANCE_1_FEATURES_EXT,
    .pNext = &coopmat_feat};
struct VkPhysicalDeviceCooperativeVectorFeaturesEXT coopvec_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_VECTOR_FEATURES_EXT,
    .pNext = &coopmat2_feat};
struct VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR dev_addr_cmd_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_ADDRESS_COMMANDS_FEATURES_KHR,
    .pNext = &coopvec_feat};
struct VkPhysicalDeviceShaderFmaFeaturesKHR fma_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FMA_FEATURES_KHR,
    .pNext = &dev_addr_cmd_feat};
struct VkPhysicalDevicePushConstantBankFeaturesNV pc_bank_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_CONSTANT_BANK_FEATURES_NV,
    .pNext = &fma_feat};
struct VkPhysicalDeviceShaderSMBuiltinsFeaturesNV sm_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SM_BUILTINS_FEATURES_NV,
    .pNext = &pc_bank_feat};
struct VkPhysicalDeviceWorkgroupMemoryExplicitLayoutFeaturesKHR workgrup_layout_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_WORKGROUP_MEMORY_EXPLICIT_LAYOUT_FEATURES_KHR,
    .pNext = &sm_feat};

#define PUT_FEAT_TEST(VAR, VAL) do {                            \
    fprintf(fp, "constexpr uint32_t HAS_##VAR## = %u;\n", VAL); \
} while(0)

static inline void
emitFeatTests(FILE* fp)
{
    /* VK_KHR_cooperative_matrix */
    PUT_FEAT_TEST(COOPMAT, coopmat_feat.cooperativeMatrix);
    PUT_FEAT_TEST(COOPMAT_ROBUST_BUF_ACCESS, coopmat_feat.cooperativeMatrixRobustBufferAccess);
    /* VK_EXT_cooperative_matrix_maintenance1 */
    PUT_FEAT_TEST(COOPMAT_PROP_2, coopmat2_feat.cooperativeMatrixProperties2);
    PUT_FEAT_TEST(COOPMAT_REDUCTIONS, coopmat2_feat.cooperativeMatrixReductions);
    PUT_FEAT_TEST(COOPMAT_CONVERSIONS, coopmat2_feat.cooperativeMatrixConversions);
    PUT_FEAT_TEST(COOPMAT_PER_ELEM_OP, coopmat2_feat.cooperativeMatrixPerElementOperations);
    PUT_FEAT_TEST(COOPMAT_GET_COORD, coopmat2_feat.cooperativeMatrixGetCoordinate);
    /* VK_EXT_cooperative_vector */
    PUT_FEAT_TEST(COOPVEC, coopvec_feat.cooperativeVector);
    PUT_FEAT_TEST(COOPVEC_TRAINING, coopvec_feat.cooperativeVectorTraining);
    PUT_FEAT_TEST(COOPVEC_ROBUST_BUF_ACCESS, coopvec_feat.cooperativeVectorRobustBufferAccess);
    /* VK_KHR_device_address_commands */
    PUT_FEAT_TEST(DEV_ADDR_CMD, dev_addr_cmd_feat.deviceAddressCommands);
    /* VK_KHR_shader_fma */
    PUT_FEAT_TEST(FMA_F16, fma_feat.shaderFmaFloat16);
    PUT_FEAT_TEST(FMA_F32, fma_feat.shaderFmaFloat32);
    PUT_FEAT_TEST(FMA_F64, fma_feat.shaderFmaFloat64);
    /* VK_NV_push_constant_bank */
    PUT_FEAT_TEST(PUSH_CONST_BANK, pc_bank_feat.pushConstantBank);
    /* VK_NV_shader_sm_builtins */
    PUT_FEAT_TEST(SM_BUILTIN, sm_feat.shaderSMBuiltins);
    /* VK_KHR_workgroup_memory_explicit_layout */
    PUT_FEAT_TEST(WORKGROUP_LAYOUT, workgroup_layout_feat.workgroupMemoryExplicitLayout);
    PUT_FEAT_TEST(WORKGROUP_SCALAR_LAYOUT,
        workgroup_layout_feat.workgroupMemoryExplicitLayoutScalarBlockLayout);
    PUT_FEAT_TEST(WORKGROUP_8_BIT, workgroup_layout_feat.workgroupMemoryExplicitLayout8BitAccess);
    PUT_FEAT_TEST(WORKGROUP16_BIT, workgroup_layout_feat.workgroupMemoryExplicitLayout16BitAccess);
    /* VULKAN_VERSION_1_1 */
    PUT_FEAT_TEST(STORAGE_16_BIT, vk11_feat.storageBuffer16BitAccess);
    PUT_FEAT_TEST(UNIFORM_16_BIT, vk11_feat.uniformAndStorageBuffer16BitAccess);
    PUT_FEAT_TEST(PUSH_CONST_16_BIT, vk11_feat.storagePushConstant16);
    PUT_FEAT_TEST(STORAGE_VAR_PTR, vk11_feat.variablePointersStorageBuffer);
    PUT_FEAT_TEST(VAR_PTR, vk11_feat.variablePointers);
    /* VULKAN_VERSION_1_2 */
    PUT_FEAT_TEST(STORAGE_8_BIT, vk12_feat.storageBuffer8BitAccess);
    PUT_FEAT_TEST(UNIFORM_8_BIT, vk12_feat.uniformAndStorageBuffer8BitAccess);
    PUT_FEAT_TEST(PUSH_CONST_8_BIT, vk12_feat.storagePushConstant8);
    PUT_FEAT_TEST(F16, vk12_feat.shaderFloat16);
    PUT_FEAT_TEST(I8, vk12_feat.shaderInt8);
    PUT_FEAT_TEST(STORAGE_ATOMIC_I64, vk12_feat.shaderBufferInt64Atomics);
    PUT_FEAT_TEST(WORKGROUP_ATOMIC_I64, vk12_feat.shaderSharedInt64Atomics);
    // TODO: uniform indexing
    PUT_FEAT_TEST(SCALAR_BLOCK_LAYOUT, vk12_feat.scalarBlockLayout);
    PUT_FEAT_TEST(UNIFORM_STD430_LAYOUT, vk12_feat.uniformBufferStandardLayout);
    PUT_FEAT_TEST(SUBGROUP_EXTENDED_TYPE, vk12_feat.shaderSubgroupExtendedTypes);
    PUT_FEAT_TEST(HOST_QUERY_RESET, vk12_feat.hostQueryReset);
    PUT_FEAT_TEST(TIMLINE_SEM, vk12_feat.timelineSemaphore);
    PUT_FEAT_TEST(BUF_DEV_ADDR, vk12_feat.bufferDeviceAddress);
    PUT_FEAT_TEST(VK_MEM, vk12_feat.vulkanMemoryModel);
    /* VULKAN_VERSION_1_3 */
    PUT_FEAT_TEST(INLINE_UNIFORM, vk13_feat.inlineUniformBlock);
    PUT_FEAT_TEST(PIPELINE_CACHE, vk13_feat.pipelineCreationCacheControl);
    PUT_FEAT_TEST(HELPER_INVOCATION_DEMOTION, vk13_feat.shaderDemoteToHelperInvocation);
    PUT_FEAT_TEST(TERMINATE_INVOCATION, vk13_feat.shaderTerminateInvocation);
    PUT_FEAT_TEST(SUBGROUP_SZ_CTRL, vk13_feat.subgroupSizeControl);
    PUT_FEAT_TEST(FULL_SUBGROUP, vk13_feat.computeFullSubgroups);
    PUT_FEAT_TEST(SYNC_2, vk13_feat.synchronization2);
    PUT_FEAT_TEST(INT_DOT_PROD, vk13_feat.shaderIntegerDotProduct);
    /* VULKAN_VERSION_1_4 */
    PUT_FEAT_TEST(SUBGROUP_ROTATE, vk14_feat.shaderSubgroupRotate);
    PUT_FEAT_TEST(SUBGROUP_ROTATE_CLUSTERED, vk14_feat.shaderSubgroupRotateClustered);
    PUT_FEAT_TEST(FLOAT_CTRL_2, vk14_feat.shaderFloatControls2);
    PUT_FEAT_TEST(EXPECT_ASSUME, vk14_feat.shaderExpectAssume);
}

#define PUT_EXT_NAME(NAME, FLAG, FP) do { \
    fputs(FLAG == 1 ? "," : "", FP);      \
    fprintf(FP, "\n    \"" NAME "\"");    \
    FLAG = 1;                             \
} while (0)                               \

static inline void
emitExtNames(FILE* fp)
{
    int flag = 0;
    fputs("constexpr const char* EXT_NAMES[] = {", fp);
    if (coopmat_feat.cooperativeMatrix) {
        PUT_EXT_NAME(VK_KHR_COOPERATIVE_MATRIX_EXTENSION_NAME, flag, fp);
    }
    if (coopmat2_feat.cooperativeMatrixProperties2) {
        PUT_EXT_NAME(VK_EXT_COOPERATIVE_MATRIX_MAINTENANCE_1_EXTENSION_NAME, flag, fp);
    }
    if (coopvec_feat.cooperativeVector) {
        PUT_EXT_NAME(VK_EXT_COOPERATIVE_VECTOR_EXTENSION_NAME, flag, fp);
    }
    if (dev_addr_cmd_feat.deviceAddressCommands) {
        PUT_EXT_NAME(VK_KHR_DEVICE_ADDRESS_COMMANDS_EXTENSION_NAME, flag, fp);
    }
    if (fma_feat.shaderFmaFloat16 | fma_feat.shaderFmaFloat32 |
        fma_feat.shaderFmaFloat64) {
        PUT_EXT_NAME(VK_KHR_SHADER_FMA_EXTENSION_NAME, flag, fp);
    }
    if (pc_bank_feat.pushConstantBank) {
        PUT_EXT_NAME(VK_NV_PUSH_CONSTANT_BANK_EXTENSION_NAME, flag, fp);
    }
    if (sm_feat.shaderSMBuiltins) {
        PUT_EXT_NAME(VK_NV_SHADER_SM_BUILTINS_EXTENSION_NAME, flag, fp);
    }
    if (workgroup_layout_feat.workgroupMemoryExplicitLayout) {
        PUT_EXT_NAME(VK_KHR_WORKGROUP_MEMORY_EXPLICIT_LAYOUT_EXTENSION_NAME, flag, fp);
    }
    fputs("\n};\n", fp);
}

void
emitFeats(FILE* fp, VkPhysicalDevice dev)
{
    /* Query features */
    struct VkPhysicalDeviceFeatures2 feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &workgroup_layout_feat};
    vkGetPhysicalDeviceFeatures2(dev, &feat);

    emitFeatTests(fp);
    emitExtNames(fp);
}

