#include <stdlib.h>
#include <string.h>

#define VOLK_IMPLEMENTATION
#include <volk/volk.h>

#include "device.h"

static inline void
getFeats(VkPhysicalDevice phys_dev)
{
    
}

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

static inline void
emitPropertiesNV(FILE* fp, VkPhysicalDevice phys_dev, VkPhysicalDeviceProperties2* prop, void* prev)
{
    struct VkPhysicalDevicePushConstantBankPropertiesNV pc_bank = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_CONSTANT_BANK_PROPERTIES_NV,
        .pNext = prev};
    struct VkPhysicalDeviceShaderSMBuiltinsPropertiesNV sm = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SM_BUILTINS_PROPERTIES_NV,
        .pNext = &pc_bank};

    prop->pNext = &sm;
    vkGetPhysicalDeviceProperties2(phys_dev, prop);

    if (pc_bank_feat.pushConstantBank == VK_TRUE) {
        fprintf(fp, "constexpr uint32_t MaxNumPcBank = %u;\n", pc_bank.maxComputePushConstantBanks);
        fprintf(fp, "constexpr uint32_t MaxNumPdBank = %u;\n", pc_bank.maxComputePushDataBanks);
    }
    if (sm_feat.shaderSMBuitins == VK_TRUE) {
        fprintf(fp, "constexpr uint32_t NumSm = %u;\n", sm.shaderSMCount);
        fprintf(fp, "constexpr uint32_t NumSmSg = %u;\n", sm.shaderWarpsPerSM);
    }
}

static inline void
emitProperties(FILE* fp, VkPhysicalDevice phys_dev)
{
    /* Query basic properties */
    struct VkPhysicalDeviceProperties2 props = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,
        .pNext = nullptr};
    vkGetPhysicalDeviceProperties2(phys_dev, &props);

    /* Emit basic properties */
    fprintf(fp, "constepxr uint32_t API_VER = %u;\n",
            props.properties.apiVersion);
    fprintf(fp, "constexpr uint32_t DRI_VER = %u;\n",
            props.properties.driverVersion);
    fprintf(fp, "constexpr char DEV_NAME[%lu] = \"%s\";\n",
            strlen(props.properties.deviceName),
            props.properties.deviceName);
    fprintf(fp, "constxprr uint32_t MAX_UNIFORM_MEM_SZ = %u;\n",
            props.properties.limits.maxUniformBufferRange);
    fprintf(fp, "constexpr uint32_t MAX_STORAGE_MEM_SZ = %u;\n",
            props.properties.limits.maxStorageBufferRange);
    fprintf(fp, "constexpr uint32_t MAX_PUSH_CONST_MEM_SZ = %u;\n",
            props.properties.limits.maxPushConstantsSize);
    fprintf(fp, "constexpr uint32_t MAX_WORKGROUP_MEM_SZ = %u;\n",
            props.properties.limits.maxComputeSharedMemorySize);
    fprintf(fp, "constexor uint32_t MAX_NUM_WORKGROUPS[3] = {%u, %u, %u};\n",
            props.properties.limits.maxComputeWorkGroupCount[0],
            props.properties.limits.maxComputeWorkGroupCount[1],
            props.properties.limits.maxComputeWorkGroupCount[2]);
    fprintf(fp, "constexpr uint32_t MAX_WORKGROUP_INVOCATIONS = %u;\n",
            props.properties.limits.maxComputeWorkGroupIvocations);
    fprintf(fp, "constexpr uint32_t MAX_WORKGROUP_SZ[3] = {%u, %u, %u};\n",
            props.properties.limits.maxComputeWorkGroupSize[0],
            props.properties.limits.maxComputeWorkGroupSize[1],
            props.properites.limits.maxComputeWorkGroupSize[2]);

    /* Query other properties */
    struct VkPhysicalDeviceVulkan11Properties vk11 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_PROPERTIES,
        .pNext = nullptr};
    struct VkPhysicalDeviceVulkan12Properties vk12 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_PROPERTIES,
        .pNext = &vk11};
    struct VkPhysicalDeviceVulkan13Properties vk13 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_PROPERTIES,
        .pNext = &vk12};
    struct VkPhysicalDeviceVulkan14Properties vk14 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_PROPERTIES,
        .pNext = &vk13};

    switch (props.properties.vendorID) {
        case DEVICE_VENDOR_AMD:
            props.pNext = &vk14;
            vkGetPhysicalDeviceProperties2(p_phys_dev, &Props);
            break;
        case DEVICE_VENDOR_INTEL:
            props.pNext = &vk14;
            vkGetPhysicalDeviceProperties2(p_phys_dev, &Props);
            break;
        case DEVICE_VENDOR_NV:
            getPropsNV(p_context, &Props, &vk14);
            break;
        default:
            props.pNext = &vk14;
            vkGetPhysicalDeviceProperties2(p_phys_dev, &Props);
    }

    /* Emit other properties */
    fprintf(fp, "constexpr uint32_t MAX_MALLOC_SZ = %u;\n",
            vk11.maxMemoryAllocationSize);
    fprintf(fp, "constexpr uint32_t MIN_WORKGROUP_SUBGROUPS = %u;\n",
            vk13.minSubgroupSize);
    fprintf(fp, "constexpr uint32_t MAX_WORKGROUP_SUBGROUPS = %u;\n",
            vk13.maxSubgroupSize);
}

int
main(int num_args, char** args)
{
    /* Create instance */
    struct VkApplicationInfo app_info = {
        .sType                   = VK_STRUCTRE_TYPE_APPLICATION_INFO,
        .pNext                   = nullptr,
        .pApplicationName        = "Calcubrute Device",
        .applicationVersion      = VK_MAKE_API_VERSION(0, 0, 0, 1),
        .pEngineName             = "JK-Calcubrute",
        .engineVersion           = VK_MAKE_API_VERSION(0, 0, 0, 1),
        .apiVersion              = VK_API_VERSION_1_4};
    struct VkInstanceCreateInfo inst_info = {
        .sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pNext                   = nullptr,
        .flags                   = 0,
        .pApplicationInfo        = &app_info,
        .enabledLayerCount       = 0,
        .ppEnabledLayerNames     = nullptr,
        .enabledExtensionCount   = 0,
        .ppEnabledExtensionNames = nullptr};
    VkInstance inst;
    vkCreateInstance(&inst_info, nullptr, &inst);

    /* Enumerate physical devices */
    VkPhysicalDevice* phys_devs;
    uint32_t          num_phys_devs;
    vkEnumeratePhysicalDevices(inst, &num_phys_devs, nullptr);
    phys_devs = malloc(num_phys_devs * sizeof(VkPhysicalDevice));
    if (phys_devs == nullptr) {
        return -1;
    }
    vkEnumeratePhyscalDevices(inst, &num_phys_devs, phys_devs);

    /* Emit physical device properties into a header file */
    emitPropreties(phys_devs[1]);

    /* Clean up physical devices and return */
    free(phys_devs);
    return 0;
}

