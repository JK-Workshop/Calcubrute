// Copyright (c) JK Workshop - All rights reserved

#if !defined(JK_CALCUBRUTE_TENSOR_H)
#define JK_CALCUBRUTE_TENSOR_H

#include <stdio.h>

#include <calcubrute/common.h>

struct CCBContext;
struct CCBMemory;

struct CCBTensorPool
{
    VkDeviceMemory mem; // invalidator
    VkBuffer       buf;
    uint8_t*       host_bases;
    uint64_t*      pg_bases;
    uint32_t       num_pgs;
}; // CCBTensorPool

struct CCBTensor
{
    uint64_t* host_bases;
    uint32_t  sz;
}; // struct CCBTensor

int
ccbTensorPoolInit(struct CCBTensorPool* tens_pool, struct CCBContext* ctx, uint64_t sz);

void
ccbTensorPoolDestroy(struct CCBTensorPool* tens_pool, struct CCBContext* ctx);

int
ccbTensorAllocate(struct CCBTensor* tens, struct CCBMemory* mem, uint32_t sz);

void
ccbTensorFree(struct CCBTensor* tens, struct CCBMemory* mem);

float16_t*
ccbTensorAccessPage(struct CCBTensor* tens, struct CCBMemory* mem, uint32_t pg_idx);

void
ccbTensorPrint(struct CCBTensor* tens, FILE* fp);

#endif // JK_CALCUBRUTE_TENSOR_H

