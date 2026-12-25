// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_CALCUBRUTE_CONTEXT_H)
#define JK_CALCUBRUTE_CONTEXT_H

#include <stdio.h>

#include <calcubrute/common.h>
#include <calcubrute/memory.h>

struct CCBContext
{
    VkPhysicalDevice  phys_devs[VK_MAX_DEVICE_GROUP_SIZE];
    VkDevice          dev;
    uint32_t          num_phys_devs;
    uint32_t          trans_queue_fam_idx;
    uint32_t          comp_queue_fam_idx;
    VkQueue           comp_queue;
    VkSemaphore       timeline_sem;
}; // struct CCBContext

int
ccbContextInit(struct CCBContext* ctx, VkInstance inst, uint32_t dev_group_idx);

void
ccbContextDestroy(struct CCBContext* ctx);

//void
//ccbContextEnableLog(uint32_t flag);

void
ccbContextPrint(struct CCBContext* ctx, FILE* fp);

#endif // JK_CALCUBRUTE_CONTEXT_H

