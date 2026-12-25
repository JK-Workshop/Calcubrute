// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_CALCUBRUTE_MEMORY_H)
#define JK_CALCUBRUTE_MEMORY_H

#include <calcubrute/common.h>
#include <calcubrute/tensor.h>

#include <volk.h>

constexpr uint64_t CCB_PAGE_SIZE = 0x2000;

struct CCBContext;

struct CCBMemory
{
    struct VkCopyDeviceMemoryInfoKHR memcpy_info;
    VkDeviceMemory                   host_vis_mem;
    VkDeviceMemory                   dev_local_mem;
    uint8_t*                         host_vis_host_base;
    uint64_t                         host_vis_dev_base;
    uint64_t                         dev_local_dev_base;
    uint32_t                         num_pg;
    uint64_t*                        entry_map;
    uint64_t*                        free_pg_pool;
    uint32_t                         free_pg_pool_top; // decrease to consume, increase to return
    VkCommandPool                    trans_cmd_pool;
    VkCommandBuffer                  trans_cmd_buf;
    VkQueue                          trans_queue;
}; // struct CCBMemory

int
ccbMemoryInit(struct CCBContext* ctx, struct CCBMemory* mem, uint64_t sz);

void
ccbMemoryDestroy(struct CCBContext* ctx, struct CCBMemory* mem);

int
ccbMemoryTransferBegin(struct CCBMemory* mem, struct CCBContext* ctx);

int
ccbMemoryTransferEnd(struct CCBMemory* mem);

void
ccbMemoryTransferFlush(struct CCBMemory* mem, struct VkSemaphoreSubmitInfo* wait_info, struct VkSemaphoreSubmitInfo* sig_info);

void
ccbMemoryUploadTensor(struct CCBMemory* mem, struct CCBTensor* tensor, uint64_t dev_local_base);

void
ccbMemoryDownloadTensor(struct CCBMemory* mem, struct CCBTensor* tensor, uint64_t dev_local_base);

void
ccbMemoryReleaseQueue(struct CCBMemory* mem, struct CCBContext* ctx);

void
ccbMemoryPrint(struct CCBMemory* mem, FILE* fp);

#endif // JK_CALCUBRUTE_MEMORY_H
