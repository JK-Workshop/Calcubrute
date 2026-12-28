// Copyright (c) JK Workshop - All rights reserved
#include <string.h>

#include <calcubrute/context.h>

char ccb_errmsg[CCB_MAX_ERRMSG_LEN] = "no error";

/**
 * @brief Loop through physical device groups and pick the one specified by dev_group_idx.
 * @param ctx CCBContext to be initialized
 * @param inst VkInstance to be queried
 * @param dev_group_idx index into device group list, specifying the one to be picked
 * @return int 0 on success, <0 on failure
 */
static inline int
pickDevGroup(struct CCBContext* ctx, VkInstance inst, uint32_t dev_group_idx)
{
    /* Query and check the number of device groups */
    uint32_t num;
    vkEnumeratePhysicalDeviceGroups(inst, &num, nullptr);
    if (dev_group_idx >= num) {
        sprintf(ccb_errmsg, "invalid device group index");
        return -1;
    }

    /* Query device group properties */
    struct VkPhysicalDeviceGroupProperties* props
        = malloc(num * sizeof(struct VkPhysicalDeviceGroupProperties));
    if (props == nullptr) {
        sprintf(ccb_errmsg, "failed to allocate memory for device group properties");
        return -1;
    }
    for (uint32_t i = 0; i < num; ++i) {
        props[i].sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GROUP_PROPERTIES;
        props[i].pNext = nullptr;
    }
    vkEnumeratePhysicalDeviceGroups(inst, &num, props);

    ctx->num_phys_devs = props[dev_group_idx].physicalDeviceCount;
    memcpy(ctx->phys_devs, props[dev_group_idx].physicalDevices,
           ctx->num_phys_devs * sizeof(VkPhysicalDevice));

    free(props);
    return 0;
}

/**
 * @brief Locate transfer and compute queue family indices of previously picked device group.
 * @param ctx CCBContext to be initialized
 * @return int 0 on success, <0 on failure
 */
static inline int
locateQueueFamIdxs(struct CCBContext* ctx)
{
    uint32_t num;
    vkGetPhysicalDeviceQueueFamilyProperties2(ctx->phys_devs[0], &num, nullptr);

    struct VkQueueFamilyProperties2* props
        = malloc(num * sizeof(struct VkQueueFamilyProperties2));
    if (props == nullptr) {
        sprintf(ccb_errmsg, "failed to allocate memory for queue family properties");
        return -1;
    }
    for (uint32_t i = 0; i < num; ++i) {
        props[i].sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
        props[i].pNext = nullptr;
    }
    vkGetPhysicalDeviceQueueFamilyProperties2(ctx->phys_devs[0], &num, props);

    /* Invalidate */
    ctx->trans_queue_fam_idx = -1;
    ctx->comp_queue_fam_idx  = -1;

    /* Check queue flags in descending order so queue appears first wins */
    for (int i = num - 1; i >= 0; --i) {
        uint32_t f = props[i].queueFamilyProperties.queueFlags;

        if ((f & (VK_QUEUE_TRANSFER_BIT | VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT))
            == VK_QUEUE_TRANSFER_BIT) {
            /* Try locating dedicated transfer queue family */
            ctx->trans_queue_fam_idx = i;
        } else if (ctx->trans_queue_fam_idx == -1 && (f & VK_QUEUE_TRANSFER_BIT)) {
            /* If failed, then locate any queue family with transfer flag */
            ctx->trans_queue_fam_idx = i;
        }

        if ((f & (VK_QUEUE_COMPUTE_BIT | VK_QUEUE_GRAPHICS_BIT)) == VK_QUEUE_COMPUTE_BIT) {
            /* Try locating dedicated compute queue family */
            ctx->comp_queue_fam_idx = i;
        } else if (ctx->comp_queue_fam_idx == -1 && (f & VK_QUEUE_COMPUTE_BIT)) {
            /* If failed, then locate any queue family with compute flag */
            ctx->comp_queue_fam_idx = i;
        }
    }

    /* Check and return */
    if (ctx->trans_queue_fam_idx == -1) {
        sprintf(ccb_errmsg, "failed to locate transfer queue family index");
        goto on_err;
    }
    if (ctx->comp_queue_fam_idx == -1) {
        sprintf(ccb_errmsg, "failed to locate compute queue family index");
        goto on_err;
    }

    return 0;

on_err:
    free(props);
    return -1;
}

/**
 * @brief
 * @return
 */
static inline struct VkPhysicalDeviceFeatures2*
collectFeats()
{
    static struct VkPhysicalDeviceCooperativeMatrixFeaturesKHR coopmat_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_KHR,
        .pNext = nullptr,
        .cooperativeMatrix = HAS_COOPMAT,
        .cooperativeMatrixRobustBufferAccess = 0};
    static struct VkPhysicalDeviceCooperativeMatrixMaintenance1FeaturesEXT coopmat2_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_MAINTENANCE_1_FEATURES_EXT,
        .pNext = &coopmat_feat,
        .cooperativeMatrixProperties2 = HAS_COOPMAT_PROP_2,
        .cooperativeMatrixReductions = HAS_COOPMAT_REDUCTIONS,
        .cooperativeMatrixConversions = HAS_COOPMAT_CONVERSIONS,
        .cooperativeMatrixPerElementOperations = HAS_COOPMAT_PER_ELEM_OP,
        .cooperativeMatrixGetCoordinate = HAS_COOPMAT_GET_COORD};
    static struct VkPhysicalDeviceCooperativeVectorFeaturesEXT coopvec_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_VECTOR_FEATURES_EXT,
        .pNext = &coopmat2_feat,
        .cooperativeVector = HAS_COOPVEC,
        .cooperativeVectorTraining = HAS_COOPVEC_TRAINING,
        .cooperativeVectorRobustBufferAccess = 0};
    static struct VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR dev_addr_cmd_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_ADDRESS_COMMANDS_FEATURES_KHR,
        .pNext = &coopvec_feat,
        .deviceAddressCommands = HAS_DEV_ADDR_CMD};
    static struct VkPhysicalDeviceShaderFmaFeaturesKHR fma_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FMA_FEATURES_KHR,
        .pNext = &dev_addr_cmd_feat,
        .shaderFmaFloat16 = HAS_FMA_F16,
        .shaderFmaFloat32 = HAS_FMA_F32,
        .shaderFmaFloat64 = HAS_FMA_F64};
    static struct VkPhysicalDevicePushConstantBankFeaturesNV pc_bank_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_CONSTANT_BANK_FEATURES_NV,
        .pNext = &fma_feat,
        .pushConstantBank = HAS_PUSH_CONST_BANK};
    static struct VkPhysicalDeviceShaderSMBuiltinsFeaturesNV sm_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_SM_BUILTINS_FEATURES_NV,
        .pNext = &pc_bank_feat,
        .shaderSMBuiltins = HAS_SM_BUILTIN};
    static struct VkPhysicalDeviceFeatures2 feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &sm_feat};
    return &feat;
}

/**
 * @brief 
 * @param ctx
 */
static inline int
createTimelineSem(struct CCBContext* ctx)
{
    int err;

    struct VkSemaphoreTypeCreateInfo type_info = {
        .sType         = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO,
        .pNext         = nullptr,
        .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE,
        .initialValue  = 0};
    struct VkSemaphoreCreateInfo info = {
        .sType         = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        .pNext         = &type_info,
        .flags         = 0};
    err = vkCreateSemaphore(ctx->dev, &info, nullptr, &ctx->timeline_sem);
    if (err != VK_SUCCESS) {
        sprintf(ccb_errmsg, "failed to create timeline semaphore with VkResult %i", err);
        return -1;
    }

    return 0;
}

inline int
ccbContextInit(struct CCBContext* ctx, VkInstance inst, uint32_t dev_group_idx)
{
    int err;

    err = pickDevGroup(ctx, inst, dev_group_idx);
    if (err != 0) {
        goto on_create_dev_err;
    }
    err = locateQueueFamIdxs(ctx);
    if (err != 0) {
        goto on_create_dev_err;
    }

    /* Create logical device */
    float priority = 1.0f;
    struct VkDeviceQueueCreateInfo queue_infos[2] = {
        {
            .sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
            .pNext            = nullptr,
            .flags            = 0,
            .queueFamilyIndex = ctx->trans_queue_fam_idx,
            .queueCount       = 1,
            .pQueuePriorities = &priority},
        {
            .sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
            .pNext            = nullptr,
            .flags            = 0,
            .queueFamilyIndex = ctx->comp_queue_fam_idx,
            .queueCount       = 1,
            .pQueuePriorities = &priority}};
    struct VkDeviceGroupDeviceCreateInfo dev_group_info = {
        .sType               = VK_STRUCTURE_TYPE_DEVICE_GROUP_DEVICE_CREATE_INFO,
        .pNext               = collectFeats(),
        .physicalDeviceCount = ctx->num_phys_devs,
        .pPhysicalDevices    = ctx->phys_devs};
    struct VkDeviceCreateInfo info = {
        .sType                   = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext                   = &dev_group_info,
        .flags                   = 0,
        .queueCreateInfoCount    = sizeof(queue_infos) / sizeof(queue_infos[0]),
        .pQueueCreateInfos       = queue_infos,
        .enabledExtensionCount   = sizeof(EXT_NAMES) / sizeof(EXT_NAMES[0]),
        .ppEnabledExtensionNames = EXT_NAMES,
        .pEnabledFeatures        = nullptr};
    err = vkCreateDevice(ctx->phys_devs[0], &info, nullptr, &ctx->dev);
    if (err != VK_SUCCESS) {
        sprintf(ccb_errmsg, "failed to create logical device with VkResult %i", err);
        goto on_create_dev_err;
    }
    volkLoadDevice(ctx->dev);

    /* Retrieve compute queue */
    struct VkDeviceQueueInfo2 dev_queue_info = {
        .sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_INFO_2,
        .pNext            = nullptr,
        .flags            = 0,
        .queueFamilyIndex = ctx->comp_queue_fam_idx,
        .queueIndex       = 0};
    vkGetDeviceQueue2(ctx->dev, &dev_queue_info, &ctx->comp_queue);

    /* Create timeline semaphore */
    err = createTimelineSem(ctx);
    if (err != VK_SUCCESS) {
        goto on_create_sem_err;
    }

    /* Print initial semaphore value */
    uint64_t sem_val;
    err = vkGetSemaphoreCounterValue(ctx->dev, ctx->timeline_sem, &sem_val);
    if (err != VK_SUCCESS) {
        sprintf(ccb_errmsg, "failed to get timeline semaphore value");
        goto on_get_sem_val_err;
    }

    printf("[Calcubrute Info] Timeline semaphore initialized to %lu\n", sem_val);

    return 0;

on_get_sem_val_err:
    vkDestroySemaphore(ctx->dev, ctx->timeline_sem, nullptr);
on_create_sem_err:
    vkDestroyDevice(ctx->dev, nullptr);
on_create_dev_err:
    ctx->dev = VK_NULL_HANDLE;
    return -1;
}

inline void
ccbContextDestroy(struct CCBContext* ctx)
{
    if (ctx->dev != VK_NULL_HANDLE) {
        vkDestroySemaphore(ctx->dev, ctx->timeline_sem, nullptr);
        vkDestroyDevice(ctx->dev, nullptr);
    }
}

static inline void
putFeat(char* str, uint32_t feat, FILE* fp)
{
    fputs(strcat(str, feat == 1 ? "ON\n" : "OFF\n"), fp);
}

static inline void
printFeats(FILE* fp)
{
    fputs(  "|__ VK_KHR_cooperative_matrix\n", fp);
    putFeat("|   |__ cooperative matrix         ", HAS_COOPMAT, fp);
    putFeat("|   |__ robust buffer access       ", HAS_COOPMAT_ROBUST_BUF_ACCESS, fp);
    fputs(  "|__ VK_EXT_cooperative_matrix_maintenance1\n", fp);
    putFeat("|   |__ properties 2               ", HAS_COOPMAT_PROP_2, fp);
    putFeat("|   |__ reductions                 ", HAS_COOPMAT_REDUCTIONS, fp);
    putFeat("|   |__ conversions                ", HAS_COOPMAT_CONVERSIONS, fp);
    putFeat("|   |__ per element operations     ", HAS_COOPMAT_PER_ELEM_OP, fp);
    putFeat("|   |__ get coordinate             ", HAS_COOPMAT_GET_COORD, fp);
    fputs(  "|__ VK_EXT_cooperative_vector\n", fp);
    putFeat("|   |__ cooperative vector         ", HAS_COOPVEC, fp);
    putFeat("|   |__ training                   ", HAS_COOPVEC_TRAINING, fp);
    putFeat("|   |__ robust buffer access       ", HAS_COOPVEC_ROBUST_BUF_ACCESS, fp);
    putFeat("|__ VK_KHR_device_address_commands ", HAS_DEV_ADDR_CMD, fp);
    fputs(  "|__ VK_KHR_shader_fma\n", fp);
    putFeat("|   |__ float16                    ", HAS_FMA_F16, fp);
    putFeat("|   |__ float32                    ", HAS_FMA_F32, fp);
    putFeat("|   |__ float64                    ", HAS_FMA_F64, fp);
    putFeat("|__ VK_NV_push_constant_bank       ", HAS_PUSH_CONST_BANK, fp);
    putFeat("|__ VK_NV_shader_sm_builtins       ", HAS_SM_BUILTIN, fp);
}

inline void
ccbContextPrint(struct CCBContext* ctx, FILE* fp)
{
    fputs("[Calcubrute Info] Context:\n", fp);
    fprintf(fp, "|__ [%s %s %u.%u.%u] * %u\n", DEV_NAME, DRI_INFO, VK_API_VERSION_MAJOR(API_VER),
                VK_API_VERSION_MINOR(API_VER), VK_API_VERSION_PATCH(API_VER), ctx->num_phys_devs);
    printFeats(fp);
    fprintf(fp, "|__ Max Push Constant Memory Size: 0x%x\n", MAX_PUSH_CONST_MEM_SZ);
    fprintf(fp, "|__ Max Uniform Memory Size: 0x%x\n", MAX_UNIFORM_MEM_SZ);
    fprintf(fp, "|__ Max Workgroup Memory Size: 0x%x\n", MAX_WORKGROUP_MEM_SZ);
    fprintf(fp, "|__ Max Memory Allocation Size: 0x%x\n", MAX_MALLOC_SZ);
    fprintf(fp, "|__ Min Number of Invocations per Subgroup: %u\n", MIN_WORKGROUP_SUBGROUPS);
    fprintf(fp, "|__ Max Number of Invocations per Subgroup: %u\n", MAX_WORKGROUP_SUBGROUPS);
    fprintf(fp, "|__ Transfer Queue Family Index: %u\n", ctx->trans_queue_fam_idx);
    fprintf(fp, "|__ Compute Queue Family Index: %u\n", ctx->comp_queue_fam_idx);

    switch (VENDOR_ID) {
    case VENDOR_AMD:
        break;
    case VENDOR_INTEL:
        break;
    case VENDOR_NV:
        if (HAS_PUSH_CONST_BANK == 1) {
            /* VK_NV_push_constant_bank */
            fprintf(fp, "|__ Max Number of Push Constant Banks: %u\n", MAX_NUM_PC_BANK);
            fprintf(fp, "|__ Max Number of Push Data Banks: %u\n", MAX_NUM_PD_BANK);
        }
        if (HAS_SM_BUILTIN == 1) {
            /* VK_NV_shader_sm_builtins */
            fprintf(fp, "|__ Number of Streaming Multiprocessors: %u\n", NUM_SM);
            fprintf(fp, "|__ Number of Subgroups per Streaming Multiprocessor: %u\n", NUM_SM_SUBGROUPS);
        }
        break;
    default:
        break;
    }
}
