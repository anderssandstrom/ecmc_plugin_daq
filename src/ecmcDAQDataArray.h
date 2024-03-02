/*************************************************************************\
* Copyright (c) 2024 PSI 
* ecmc is distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution. 
*
*  ecmcDAQDataArray.h
*
*  Created on: Mar 01, 2024
*      Author: anders sandstrom
*
\*************************************************************************/
#ifndef ECMC_DAQ_DATA_ARRAY_H_
#define ECMC_DAQ_DATA_ARRAY_H_

#include <stdexcept>
#include <vector>
#include <string>
#include "ecmcDAQDataChannel.h"

/* Class to fromat an array of ecmcDAQDataChannels with headers and push over asyn to epics */
class ecmcDAQDataArray {
 public:
  ecmcDAQDataArray(size_t nelm);
  ~ecmcDAQDataArray();
  void     connectToDataSources();
  void     execute();
  void     addChannel(int type);
  // Always add to last added channel
  void     addDataItemToChannel(char* name, int format);

private:
  double  *buffer_;
  std::vector<ecmcDAQDataChannel*>  dataChannels_;
  size_t channelCounter_;
  size_t dataElementCount_;
  size_t totalElementCount_;
  size_t firstDataElementIndex_;
};

#endif  /* ECMC_DAQ_DATA_ARRAY_H_ */


  
