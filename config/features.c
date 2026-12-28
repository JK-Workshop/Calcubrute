#include "config.h"

struct VkPhysicalDeviceCooperativeMatrixFeaturesKHR coopmat_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_KHR,
    .pNext = nullptr};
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

static inline void
emitFeatTests(FILE* fp)
{
    /* VK_KHR_cooperative_matrix */
    fprintf(fp, "constexpr uint32_t HAS_COOPMAT = %u;\n", coopmat_feat.cooperativeMatrix);
    fprintf(fp, "constexpr uint32_t HAS_COOPMAT_ROBUST_BUF_ACCESS = %u;\n",
            coopmat_feat.cooperativeMatrixRobustBufferAccess);
    /* VK_EXT_cooperative_matrix_maintenance1 */
    fprintf(fp, "constexpr uint32_t HAS_COOPMAT_PROP_2 = %u;\n",
            coopmat2_feat.cooperativeMatrixProperties2);
    fprintf(fp, "constexpr uint32_t HAS_COOPMAT_REDUCTIONS = %u;\n",
            coopmat2_feat.cooperativeMatrixReductions);
    fprintf(fp, "constexpr uint32_t HAS_COOPMAT_CONVERSIONS = %u;\n",
            coopmat2_feat.cooperativeMatrixConversions);
    fprintf(fp, "constexpr uint32_t HAS_COOPMAT_PER_ELEM_OP = %u;\n",
            coopmat2_feat.cooperativeMatrixPerElementOperations);
    fprintf(fp, "constexpr uint32_t HAS_COOPMAT_GET_COORD = %u;\n",
            coopmat2_feat.cooperativeMatrixGetCoordinate);
    /* VK_EXT_cooperative_vector */
    fprintf(fp, "constexpr uint32_t HAS_COOPVEC = %u;\n", coopvec_feat.cooperativeVector);
    fprintf(fp, "constexpr uint32_t HAS_COOPVEC_TRAINING = %u\n",
            coopvec_feat.cooperativeVectorTraining);
    fprintf(fp, "constexpr uint32_t HAS_COOPVEC_ROBUST_BUF_ACCESS = %u;\n",
            coopvec_feat.cooperativeVectorRobustBufferAccess);
    /* VK_KHR_device_address_commands */
    fprintf(fp, "constexpr uint32_t HAS_DEV_ADDR_CMD = %u;\n",
            dev_addr_cmd_feat.deviceAddressCommands);
    /* VK_KHR_shader_fma */
    fprintf(fp, "constexpr uint32_t HAS_FMA_F16 = %u;\n", fma_feat.shaderFmaFloat16);
    fprintf(fp, "constexpr uint32_t HAS_FMA_F32 = %u;\n", fma_feat.shaderFmaFloat32);
    fprintf(fp, "constexpr uint32_t HAS_FMA_F64 = %u;\n", fma_feat.shaderFmaFloat64);
    /* VK_NV_push_constant_bank */
    fprintf(fp, "constexpr uint32_t HAS_PUSH_CONST_BANK = %u;\n",
            pc_bank_feat.pushConstantBank);
    /* VK_NV_shader_sm_builtins */
    fprintf(fp, "constexpr uint32_t HAS_SM_BUILTIN = %u;\n", sm_feat.shaderSMBuiltins);
}

#define PUT_EXT_NAME(NAME, FLAG, FP) do { \
    fputs(FLAG == 1 ? "," : "", FP);      \
    fputs("\n    " NAME, FP);             \
    FLAG = 1;                             \
} while (0)                               \

static inline void
emitExtNames(FILE* fp)
{
    int flag = 0;
    fputs("static const char* EXT_NAMES[] = {", fp);
    if (coopmat_feat.cooperativeMatrix) {
        PUT_EXT_NAME("VK_KHR_COOPERATIVE_MATRIX_EXTENSION_NAME", flag, fp);
    }
    if (coopmat2_feat.cooperativeMatrixProperties2) {
        PUT_EXT_NAME("VK_EXT_COOPERATIVE_MATRIX_MAINTENANCE_1_EXTENSION_NAME", flag, fp);
    }
    if (coopvec_feat.cooperativeVector) {
        PUT_EXT_NAME("VK_EXT_COOPERATIVE_VECTOR_EXTENSION_NAME", flag, fp);
    }
    if (dev_addr_cmd_feat.deviceAddressCommands) {
        PUT_EXT_NAME("VK_KHR_DEVICE_ADDRESS_COMMANDS_EXTENSION_NAME", flag, fp);
    }
    if (fma_feat.shaderFmaFloat16 | fma_feat.shaderFmaFloat32 |
        fma_feat.shaderFmaFloat64) {
        PUT_EXT_NAME("VK_KHR_SHADER_FMA_EXTENSION_NAME", flag, fp);
    }
    if (pc_bank_feat.pushConstantBank) {
        PUT_EXT_NAME("VK_NV_PUSH_CONSTANT_BANK_EXTENSION_NAME", flag, fp);
    }
    if (sm_feat.shaderSMBuiltins) {
        PUT_EXT_NAME("VK_NV_SHADER_SM_BUILTINS_EXTENSION_NAME", flag, fp);
    }
    fputs("\n};", fp);
}

void
emitFeats(FILE* fp, VkPhysicalDevice dev)
{
    /* Query features */
    struct VkPhysicalDeviceFeatures2 feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &sm_feat};
    vkGetPhysicalDeviceFeatures2(dev, &feat);

    emitFeatTests(fp);
    emitExtNames(fp);
}

