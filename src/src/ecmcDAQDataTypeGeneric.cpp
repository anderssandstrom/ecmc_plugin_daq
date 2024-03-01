/*************************************************************************\
* Copyright (c) 2024 PSI
* ecmc is distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution. 
*
*  ecmcDAQDataTypeGeneric.cpp
*
*  Created on: March 1, 2024
*      Author: anders sandstrom
*      Credits to  https://github.com/sgreg/dynamic-loading 
*
\*************************************************************************/

// Needed to get headers in ecmc right...
#define ECMC_IS_PLUGIN

#include <sstream>
#include "ecmcDAQDataTypeGeneric.h"
#include "ecmcPluginClient.h"

ecmcDAQDataTypeGeneric::ecmcDAQDataTypeGeneric(char *ecTimeRising,char *ecTimeFalling){

  sEcTimeRising_           = ecTimeRising;
  sEcTimeFalling_          = ecTimeFalling;
  dataItemTimeRising_      = NULL;
  dataItemInfoTimeRising_  = NULL;
  dataItemTimeFalling_     = NULL;
  dataItemInfoTimeFalling_ = NULL;
  for(int i=0; i< ECMC_DAQ_DATA_TYPE_1_DATA_ELEMENTS, ++i) {
    buffer_[i] = 0.0;
  }
}

ecmcDAQDataTypeGeneric::~ecmcDAQDataTypeGeneric() {
  delete(dataItemTimeRising_);
  delete(dataItemInfoTimeRising_);
  delete(dataItemTimeFalling_);
  delete(dataItemInfoTimeFalling_);
}

void ecmcDAQDataTypeGeneric::connectToDataSources() {
  if( dataSourceLinked_ ) {
    return;
  }

  // Get data item for 
  dataItemTimeRising_ = (ecmcDataItem*) getEcmcDataItem(sEcTimeRising_.c_str());
  
  if(!dataItemTimeRising_) {
    throw std::runtime_error( "ERROR: Dataitem for time rinsing edge NULL." );
  }
  dataItemInfoTimeRising_ = dataItemTimeRising_->getDataItemInfo();

  if(!dataItemInfoTimeRising_) {
    throw std::runtime_error( "ERROR: Dataiteminfo for time rising edge NULL." );
  }

  // Get source nexttime dataItem
  sourceDataNexttimeItem_        = (ecmcDataItem*) getEcmcDataItem(cfgDataNexttimeStr_);
  if(!sourceDataNexttimeItem_) {
    SCOPE_DBG_PRINT("ERROR: Source nexttime dataitem NULL.\n");
    throw std::runtime_error( "ERROR: Source nexttime dataitem NULL." );
  }
  sourceDataNexttimeItemInfo_ = sourceDataNexttimeItem_->getDataItemInfo();
  
  if(!sourceDataNexttimeItemInfo_) {
    SCOPE_DBG_PRINT("ERROR: Source nexttime dataitem info NULL.\n");
    throw std::runtime_error( "ERROR: Source nexttime dataitem info NULL." );
  }

  // Get trigg dataItem
  sourceTriggItem_        = (ecmcDataItem*) getEcmcDataItem(cfgTriggStr_);
  if(!sourceTriggItem_) {
    SCOPE_DBG_PRINT("ERROR: Trigg dataitem NULL.\n");
    throw std::runtime_error( "ERROR: Trigg dataitem NULL." );
  }
  
  sourceTriggItemInfo_ = sourceTriggItem_->getDataItemInfo();
  if(!sourceTriggItemInfo_) {
    SCOPE_DBG_PRINT("ERROR: Trigg dataitem info NULL.\n");
    throw std::runtime_error( "ERROR: Trigg dataitem info NULL." );
  }

  if( sourceTriggItem_->read((uint8_t*)(&oldTriggTime_),sourceTriggItemInfo_->dataElementSize)){
    SCOPE_DBG_PRINT("ERROR: Failed read trigg time.\n");
    throw std::runtime_error( "ERROR: Failed read trigg time." );
  }
  
  if(!sourceDataTypeSupported(sourceDataItem_->getEcmcDataType())) {
    SCOPE_DBG_PRINT("ERROR: Source data type not suppported.\n");
    throw std::runtime_error( "ERROR: Source data type not suppported.");
  }
  
  // Register asyn parameters
  initAsyn();

  dataSourceLinked_ = 1;
  scopeState_       = ECMC_SCOPE_STATE_WAIT_TRIGG;

}

void ecmcDAQDataTypeGeneric::execute() {

}

size_t ecmcDAQDataTypeGeneric::getDataElementCount() {
  return ECMC_DAQ_DATA_TYPE_1_DATA_ELEMENTS;
}

double* ecmcDAQDataTypeGeneric::getDataPtr() {
  return &buffer[0];
}

double ecmcDAQDataTypeGeneric::getType() {
  return ECMC_DAQ_DATA_TYPE_1_ID;
}
