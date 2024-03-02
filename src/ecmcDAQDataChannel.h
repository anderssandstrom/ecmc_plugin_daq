/*************************************************************************\
* Copyright (c) 2024 PSI 
* ecmc is distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution. 
*
*  ecmcDAQDataChannel.h
*
*  Created on: Mar 01, 2024
*      Author: anders sandstrom
*
\*************************************************************************/
#ifndef ECMC_DAQ_DATA_CHANNEL_H_
#define ECMC_DAQ_DATA_CHANNEL_H_

#include <stdexcept>
#include <vector>
#include <string>

/* Class for an data channel */
class ecmcDAQDataChannel {
 public:
  ecmcDAQDataChannel(int type);
  ~ecmcDAQDataChannel();
  void     connectToSources();
  void     addDataItem(char* name, int timeFormat);
  size_t   getDataElementCount();
  double   getData();
  bool     empty();

private:
  std::vector<ecmcDAQChannelItem*>  dataItems_;
  size_t itemCounter_;
  double type_;
  size_t dataElementCount_;
};

#endif  /* ECMC_DAQ_DATA_CHANNEL_H_ */


  
