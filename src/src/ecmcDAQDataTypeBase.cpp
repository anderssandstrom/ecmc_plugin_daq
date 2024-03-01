/*************************************************************************\
* Copyright (c) 2024 PSI
* ecmc is distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution. 
*
*  ecmcDAQDataTypeBase.cpp
*
*  Created on: March 1, 2024
*      Author: anders sandstrom
*      Credits to  https://github.com/sgreg/dynamic-loading 
*
\*************************************************************************/

// Needed to get headers in ecmc right...
#define ECMC_IS_PLUGIN

#include <sstream>
#include "ecmcDAQDataTypeBase.h"
#include "ecmcPluginClient.h"

ecmcDAQDataTypeBase::ecmcDAQDataTypeBase(int type, char* name){
  dataSourceLinked_ = 0;
  name_ = name;
  type_ = type;
}

ecmcDAQDataTypeBase::~ecmcDAQDataTypeBase() {
}

bool ecmcDAQDataTypeBase::getDataSourcesLinked() {
  return dataSourceLinked_;
}

char* ecmcDAQDataTypeBase::getName() {
  return name_.c_str();
}

int ecmcDAQDataTypeBase::getType() {
  return type_;
}

void ecmcDAQDataTypeBase::printEcDataArray(uint8_t*       data, 
                                 size_t         size,
                                 ecmcEcDataType dt,
                                 int objId) {
  printf("INFO: Scope id: %d, data: ",objId);

  size_t dataElementSize = getEcDataTypeByteSize(dt);

  uint8_t *pData = data;
  for(unsigned int i = 0; i < size / dataElementSize; ++i) {    
    if(i % 10 == 0) {
      printf("\n");
    } else {
      printf(", ");
    }
    switch(dt) {
      case ECMC_EC_U8:        
        printf("%hhu",getUint8(pData));
        break;
      case ECMC_EC_S8:
        printf("%hhd",getInt8(pData));
        break;
      case ECMC_EC_U16:
        printf("%hu",getUint16(pData));
        break;
      case ECMC_EC_S16:
        printf("%hd",getInt16(pData));
        break;
      case ECMC_EC_U32:
        printf("%u",getUint32(pData));
        break;
      case ECMC_EC_S32:
        printf("%d",getInt32(pData));
        break;
      case ECMC_EC_U64:
        printf("%" PRIu64 "",getInt64(pData));
        break;
      case ECMC_EC_S64:
        printf("%" PRId64 "",getInt64(pData));
        break;
      case ECMC_EC_F32:
        printf("%f",getFloat32(pData));
        break;
      case ECMC_EC_F64:
        printf("%lf",getFloat64(pData));
        break;
      default:
        break;
    }

    pData += dataElementSize;
  }
  printf("\n");
}

uint8_t   ecmcDAQDataTypeBase::getUint8(uint8_t* data) {
  return *data;
}

int8_t    ecmcDAQDataTypeBase::getInt8(uint8_t* data) {
  int8_t* p=(int8_t*)data;
  return *p;
}

uint16_t  ecmcDAQDataTypeBase::getUint16(uint8_t* data) {
  uint16_t* p=(uint16_t*)data;
  return *p;
}

int16_t   ecmcDAQDataTypeBase::getInt16(uint8_t* data) {
  int16_t* p=(int16_t*)data;
  return *p;
}

uint32_t  ecmcDAQDataTypeBase::getUint32(uint8_t* data) {
  uint32_t* p=(uint32_t*)data;
  return *p;
}

int32_t   ecmcDAQDataTypeBase::getInt32(uint8_t* data) {
  int32_t* p=(int32_t*)data;
  return *p;
}

uint64_t  ecmcDAQDataTypeBase::getUint64(uint8_t* data) {
  uint64_t* p=(uint64_t*)data;
  return *p;
}

int64_t   ecmcDAQDataTypeBase::getInt64(uint8_t* data) {
  int64_t* p=(int64_t*)data;
  return *p;
}

float     ecmcDAQDataTypeBase::getFloat32(uint8_t* data) {
  float* p=(float*)data;
  return *p;
}

double    ecmcDAQDataTypeBase::getFloat64(uint8_t* data) {
  double* p=(double*)data;
  return *p;
}

size_t ecmcDAQDataTypeBase::getEcDataTypeByteSize(ecmcEcDataType dt){
  switch(dt) {
  case ECMC_EC_NONE:
    return 0;
    break;

  case ECMC_EC_B1:
    return 1;
    break;

  case ECMC_EC_B2:
    return 1;
    break;

  case ECMC_EC_B3:
    return 1;
    break;

  case ECMC_EC_B4:
    return 1;
    break;

  case ECMC_EC_U8:
    return 1;
    break;

  case ECMC_EC_S8:
    return 1;
    break;

  case ECMC_EC_U16:
    return 2;
    break;

  case ECMC_EC_S16:
    return 2;
    break;

  case ECMC_EC_U32:
    return 4;
    break;

  case ECMC_EC_S32:
    return 4;
    break;

  case ECMC_EC_U64:
    return 8;
    break;

  case ECMC_EC_S64:
    return 8;
    break;

  case ECMC_EC_F32:
    return 4;
    break;

  case ECMC_EC_F64:
    return 8;
    break;

  default:
    return 0;
    break;
  }

  return 0;
}

asynParamType ecmcDAQDataTypeBase::getResultAsynDTFromEcDT(ecmcEcDataType ecDT) {
  
/*typedef enum {
    asynParamNotDefined,
    asynParamInt32,
    asynParamUInt32Digital,
    asynParamFloat64,
    asynParamOctet,
    asynParamInt8Array,
    asynParamInt16Array,
    asynParamInt32Array,
    asynParamFloat32Array,
    asynParamFloat64Array,
    asynParamGenericPointer
} asynParamType;*/

  switch(ecDT) {
    case ECMC_EC_NONE:
    return asynParamNotDefined;
    break;
    case ECMC_EC_B1 :
    return asynParamNotDefined;
    break;
    case ECMC_EC_B2 :
    return asynParamNotDefined;
    break;
    case ECMC_EC_B3 :
    return asynParamNotDefined;
    break;
    case ECMC_EC_B4 :
    return asynParamNotDefined;
    break;
    case ECMC_EC_U8 :
    return asynParamInt8Array;    
    break;
    case ECMC_EC_S8 :
    return asynParamInt8Array;
    break;
    case ECMC_EC_U16:
    return asynParamInt16Array;
    break;
    case ECMC_EC_S16:
    return asynParamInt16Array;
    break;
    case ECMC_EC_U32:
    return asynParamInt32Array;
    break;
    case ECMC_EC_S32:
    return asynParamInt32Array;
    break;
    case ECMC_EC_U64:
    return asynParamNotDefined;
    break;
    case ECMC_EC_S64:
    return asynParamNotDefined;
    break;
    case ECMC_EC_F32:
    return asynParamFloat32Array;
    break;
    case ECMC_EC_F64:
    return asynParamFloat64Array;
    break;
    default:
    return asynParamNotDefined;
    break;
  }
  return asynParamNotDefined;
}

// Avoid issues with std:to_string()
std::string ecmcDAQDataTypeBase::to_string(int value) {
  std::ostringstream os;
  os << value;
  return os.str();
}
