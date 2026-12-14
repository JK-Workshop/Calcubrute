#include "device.h"

struct VkPhysicalDevicePushConstantBankFeaturesNV pc_bank_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_CONSTANT_BANK_FEATURES_NV,
    .pNext = nullptr};
struct VkPhysicalDeviceShaderSMBuiltinsFeaturesNV sm_feat = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SM_BUILTINS_FEATURES_NV,
    .pNext = &pc_bank_feat};

void
queryFeatures(VkPhysicalDevice dev)
{
    struct VkPhysicalDeviceFeatures2 base = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &sm_feat};
    vkGetPhysicalDeviceFeatures2(dev, &base);
}

