#include <stdint.h>

#include <volk.h>

constexpr uint32_t VENDOR_AMD   = 0x1002;
constexpr uint32_t VENDOR_INTEL = 0x8086;
constexpr uint32_t VENDOR_NV    = 0x10DE;
constexpr uint32_t HAS_COOPMAT = 0;
constexpr uint32_t HAS_COOPMAT_ROBUST_BUF_ACCESS = 0;
constexpr uint32_t HAS_COOPMAT_PROP_2 = 0;
constexpr uint32_t HAS_COOPMAT_REDUCTIONS = 0;
constexpr uint32_t HAS_COOPMAT_CONVERSIONS = 0;
constexpr uint32_t HAS_COOPMAT_PER_ELEM_OP = 0;
constexpr uint32_t HAS_COOPMAT_GET_COORD = 0;
constexpr uint32_t HAS_COOPVEC = 0;
constexpr uint32_t HAS_COOPVEC_TRAINING = 0;
constexpr uint32_t HAS_COOPVEC_ROBUST_BUF_ACCESS = 0;
constexpr uint32_t HAS_DEV_ADDR_CMD = 1;
constexpr uint32_t HAS_FMA_F16 = 1;
constexpr uint32_t HAS_FMA_F32 = 1;
constexpr uint32_t HAS_FMA_F64 = 1;
constexpr uint32_t HAS_PUSH_CONST_BANK = 1;
constexpr uint32_t HAS_SM_BUILTIN = 1;
static const char* EXT_NAMES[] = {
VK_KHR_DEVICE_ADDRESS_COMMANDS_EXTENSION_NAME,
VK_KHR_SHADER_FMA_EXTENSION_NAME,
VK_NV_PUSH_CONSTANT_BANK_EXTENSION_NAME,
VK_NV_SHADER_SM_BUILTINS_EXTENSION_NAME
};
constexpr uint32_t API_VER = 4211046;
constexpr uint32_t DRI_VER = 2501394432;
constexpr char DEV_NAME[20] = "NVIDIA GeForce MX550";
constexpr uint32_t MAX_UNIFORM_MEM_SZ = 65536;
constexpr uint32_t MAX_STORAGE_MEM_SZ = 4294967295;
constexpr uint32_t MAX_PUSH_CONST_MEM_SZ = 256;
constexpr uint32_t MAX_WORKGROUP_MEM_SZ = 49152;
constexpr uint32_t MAX_NUM_WORKGROUPS[3] = {2147483647, 65535, 65535};
constexpr uint32_t MAX_WORKGROUP_INVOCATIONS = 1024;
constexpr uint32_t MAX_WORKGROUP_SZ[3] = {1024, 1024, 64};
constexpr uint32_t MAX_NUM_PC_BANK = 1;
constexpr uint32_t MAX_NUM_PD_BANK = 8;
constexpr uint32_t NUM_SM = 16;
constexpr uint32_t NUM_SM_SUBGROUPS = 32;
constexpr uint32_t MAX_MALLOC_SZ = 4294967295;
constexpr uint32_t MIN_WORKGROUP_SUBGROUPS = 32;
constexpr uint32_t MAX_WORKGROUP_SUBGROUPS = 32;
