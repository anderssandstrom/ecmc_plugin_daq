/*************************************************************************\
* Copyright (c) 2024 PSI 
* ecmc is distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution. 
*
*  ecmcDAQDataTypeGeneric.h
*
*  Created on: Mar 01, 2024
*      Author: anders sandstrom
*
\*************************************************************************/
#ifndef ECMC_DAQ_DATATYPE_1_H_
#define ECMC_DAQ_DATATYPE_1_H_

#include <stdexcept>
#include "ecmcDataItem.h"
#include <string>
#include "ecmcDAQDataTypeBase.h"
#include "ecmcDataItem.h"
#include <vector>

#define ECMC_DAQ_DATA_TYPE_1_DATA_ELEMENTS 2
class ecmcDAQDataTypeGeneric : public ecmcDAQDataTypeBase {
 public:

  ecmcDAQDataTypeGeneric();
  ~ecmcDAQDataTypeGeneric();
  void     connectToDataSources();
  void     execute();
  size_t   getDataElementCount();
  double*  getDataPtr();
  double   getType();
  void     addEcData(char* ec)

private:
  std::string sEcTimeRising_;
  std::string sEcTimeFalling_;

  double     *buffer_;
  ecmcEc     *ecMaster_;
  static std::vector<ecmcEcEntry*>  entries;
};

#endif  /* ECMC_DAQ_DATATYPE_1_H_ */


  