/*************************************************************************\
* Copyright (c) 2024 PSI 
* ecmc is distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution. 
*
*  ecmcDAQDataTypeBase.h
*
*  Created on: Mar 01, 2024
*      Author: anders sandstrom
*
\*************************************************************************/
#ifndef ECMC_DAQ_DATATYPE_BASE_H_
#define ECMC_DAQ_DATATYPE_BASE_H_

#include <stdexcept>
#include "ecmcDataItem.h"
#include <string>

class ecmcDAQDataTypeBase {
 public:

  ecmcDAQDataTypeBase(int type, char* name);
  ~ecmcDAQDataTypeBase();  

  virtual void          connectToDataSources() = 0;
  virtual void          execute() = 0;
  virtual size_t        getDataElementCount() = 0;
  virtual double*       getDataPtr() = 0;
  bool                  getDataSourcesLinked();
  char*                 getName();
  int                   getType();

 protected:
  bool dataSourceLinked_;
  std::string name_;
  int type_;

  // Some generic utility functions
  static uint8_t        getUint8(uint8_t* data);
  static int8_t         getInt8(uint8_t* data);
  static uint16_t       getUint16(uint8_t* data);
  static int16_t        getInt16(uint8_t* data);
  static uint32_t       getUint32(uint8_t* data);
  static int32_t        getInt32(uint8_t* data);
  static uint64_t       getUint64(uint8_t* data);
  static int64_t        getInt64(uint8_t* data);
  static float          getFloat32(uint8_t* data);
  static double         getFloat64(uint8_t* data);
  static size_t         getEcDataTypeByteSize(ecmcEcDataType dt);
  static void           printEcDataArray(uint8_t*       data, 
                                         size_t         size,
                                         ecmcEcDataType dt,
                                         int objId);
  static std::string    to_string(int value);
};

#endif  /* ECMC_DAQ_DATATYPE_BASE_H_ */
