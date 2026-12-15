#pragma once
#include <cstdint>
#include <cstddef>
enum ecmcEcDataType { ECMC_EC_NONE, ECMC_EC_B1, ECMC_EC_B2, ECMC_EC_B3, ECMC_EC_B4, ECMC_EC_U8, ECMC_EC_S8, ECMC_EC_U16, ECMC_EC_S16, ECMC_EC_U32, ECMC_EC_S32, ECMC_EC_U64, ECMC_EC_S64, ECMC_EC_F32, ECMC_EC_F64 };
struct ecmcDataItemInfo { uint8_t* data; size_t dataElementSize; size_t dataSize; ecmcEcDataType dataType; };
struct ecmcDataItem { ecmcDataItemInfo info; ecmcDataItemInfo* getDataItemInfo() { return &info; } };
