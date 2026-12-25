#include <stdlib.h>
#include <string.h>

#define VOLK_IMPLEMENTATION
#include <volk.h>

#include "config.h"

int
main(int num_args, char** args)
{
    int err;

    /* Initialize Volk */
    err = volkInitialize();
    if (err != VK_SUCCESS) {
        fprintf(stderr, "[Error] could not find any Vulkan loader\n");
        return -1;
    }

    /* Create instance */
    struct VkApplicationInfo app_info = {
        .sType                   = VK_STRUCTURE_TYPE_APPLICATION_INFO,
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
    err = vkCreateInstance(&inst_info, nullptr, &inst);
    if (err != VK_SUCCESS) {
        fprintf(stderr, "[Error] failed to create instance.\n");
        return -1;
    }
    volkLoadInstance(inst);

    /* Enumerate physical devices */
    VkPhysicalDevice* devs;
    uint32_t num_devs;
    vkEnumeratePhysicalDevices(inst, &num_devs, nullptr);
    devs = malloc(num_devs * sizeof(VkPhysicalDevice));
    if (devs == nullptr) {
        return -1;
    }
    vkEnumeratePhysicalDevices(inst, &num_devs, devs);

    FILE* fp = fopen(strcat(args[0], "../include/calcubrute/__device.h"), "w");
    if (fp == nullptr) {
        fprintf(stderr, "[Error] failed to open target file.\n");
        vkDestroyInstance(inst, nullptr);
        return -1;
    }
    emitHeaders(fp);
    emitFeats(fp, devs[1]);
    emitProps(fp, devs[1]);
    emitHelpers(fp);
    fclose(fp);

    /* Cleanup */
    free(devs);
    vkDestroyInstance(inst, nullptr);
    return 0;
}


