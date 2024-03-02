/*************************************************************************\
* Copyright (c) 2024 PSI 
* ecmc is distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution. 
*
*  ecmcDAQChannelItem.h
*
*  Created on: Mar 01, 2024
*      Author: anders sandstrom
*
\*************************************************************************/
#ifndef ECMC_DAQ_CHANNEL_ITEM_H_
#define ECMC_DAQ_CHANNEL_ITEM_H_

#include <stdexcept>
#include <vector>
#include <string>
#include "ecmcDataItem.h"

enum class ecmcDAQDataFormat { raw = 0,
                               time_micro_s = 1,
                               time_micro_s_minus_period = 2,
                               time_ns_minus_period = 3
                             };

/* Class to store one data item
*  name                           : ecmc parameter name, example ec0.s1.positionActual01, ax1.enc.posact, ...
*  format                         : Format the data in these ways:
*     0=raw                       : Take raw value (do not apply special format)
*     1=time_micro_s              : Time: Recalc 64bit nano seconds to 32 bit micro second counter
*     2=time_micro_s_minus_period : Time: Recalc 64bit nano seconds to 32 bit micro second counter minus one ec-period.
*                                   Useful for oversampling slaves where normally the nextsync time is available.
*                                   The calculated time then would correspond to the first data in the array recived.
*     3=time_ns_minus_period      : Time: Raw value minus one period.
*/

class ecmcDAQChannelItem {
  public:
  ecmcDAQChannelItem(char* name, ecmcDAQDataFormat format) {
    dataItem_     = NULL;
    dataItemInfo_ = NULL;
    name_         = name;
    format_       = format; // micro s in int32
    sampleTimeCompensation_ = 0;
    dataIndexToReturn_ = 0;
    dataElementCount_  = 0;
  }
  
  void connectToSource()  {
    // Get data item
    dataItem_ = (ecmcDataItem*) getEcmcDataItem(name_.c_str());
    if(!dataItem_) {
      printf("ERROR: DataItem %s NULL.\n", name_.c_str());
      throw std::runtime_error( "ERROR: DataItem NULL." );
    }

    dataItemInfo_ = dataItem_->getDataItemInfo();
    if(!dataItemInfo_) {
      printf("ERROR: DataItemInfo %s NULL.\n", name_.c_str());
      throw std::runtime_error( "ERROR: DataItemInfo NULL." );
    }
 
    dataElementCount_ = dataItemInfo_->dataSize / dataItemInfo_->dataElementSize;
    // Execute here to be sure that startup.cmd of ecmc(cfg) has been executed.
    switch(format_) {
     case ecmcDAQDataFormat.time_micro_s_minus_period:
       sampleTimeCompensation_ = getEcmcSampleTimeMS()*1000;
       break;
     case ecmcDAQDataFormat.time_ns_minus_period:
       sampleTimeCompensation_ = getEcmcSampleTimeMS()*1000000;
       break;
     default:
       sampleTimeCompensation_ = 0;
       break;
    }
  }


  /*struct ecmcDataItemInfo {
  char          *name;
  uint8_t       *data;
  size_t         dataSize;
  size_t         dataElementSize;
  size_t         dataBitCount;
  ecmcEcDataType dataType;
  ecmcDataDir    dataDirection;
  double         dataUpdateRateMs;
  int            dataPointerValid;
  };*/

  /* Return data: 
  *  if "first" is set to true the first data point will be returned.
  *  if "first" is set to false the the next data point will be returned.
  *  looping with false will return new data for each call untill theres no more data
  *  before call, check if data is available with notEmpty()
  */
  double getData(bool first) {
    if(first) {
      dataIndexToReturn_ = 0;
    }
    
    dataIndexToReturn_++;
  }
  
  /* Retruns true if all data have been retruned with getData().
  */
  bool   empty(){
    return dataIndexToReturn_ >= dataElementCount_;
  }

  size_t   getDataElementCount(){ 
    return dataElementCount_;
  }

  ecmcDataItem* dataItem_;
  ecmcDataItemInfo* dataItemInfo_;
  std::string name_;
  ecmcDAQDataFormat format_;
  double sampleTimeCompensation_;
  size_t dataIndexToReturn_;
  size_t dataElementCount_; 
};
#endif  /* ECMC_DAQ_CHANNEL_ITEM_H_ */

