7/*************************************************************************\
* Copyright (c) 2024 PSI
* ecmc is distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution. 
*
*  ecmcDAQDataArray.cpp
*
*  Created on: March 1, 2024
*      Author: anders sandstrom
*      Credits to  https://github.com/sgreg/dynamic-loading 
*
\*************************************************************************/

// Needed to get headers in ecmc right...
#define ECMC_IS_PLUGIN

#include <sstream>
#include "ecmcDAQDataArray.h"
#include "ecmcPluginClient.h"

ecmcDAQDataArray::ecmcDAQDataArray(size_t nelm){
  channelCounter_ = 0;
  dataElementCount_= 0;
  totalElementCount_ = 0;
  firstDataElementIndex_ = 0;
}

ecmcDAQDataArray::~ecmcDAQDataArray() {

}

void  ecmcDAQDataArray::addChannel(int type) {
  dataChannels_.push_back(new ecmcDAQDataChannel(type);
  channelCounter_++;
}

void ecmcDAQDataArray::addDataItemToChannel(char* name, int format) {
  // Always add to last added channel
  dataChannels_.back().addDataItem(name, format);
}

void ecmcDAQDataArray::connectToDataSources() {
  if( dataSourceLinked_ ) {
    return;
  }

  dataElementCount_ = 0;

  for(std::vector<ecmcDAQDataChannel*>::iterator pDataCh = dataChannels_.begin(); pDataCh != dataChannels_.end(); ++pDataCh) {
    if(!(*pDataCh)) {
      throw std::runtime_error( "Channel empty..");
    }
    (*pDataCh)->connectToSources();
    dataElementCount_ = dataElementCount_ + (*pDataCh)->getDataElementCount();
  }
  
  // Header: First element is time stamp then 4 elements per channel
  totalElementCount_ = dataElementCount_ + channelCounter_ * 4 + 1;

  // Now we we can finally allocate teh buffer (ecmc is still not in realtime, enterRT)
  buffer_ = new double [totalElementCount_];
  memset(buffer_,0,sizeof(buffer_))
  
  // Build header
  buildArrayHeader();

  // Register asyn parameters
  initAsyn();

  dataSourceLinked_ = 1;
}

/* Prepare header first in array, 4 elements per channel:
*  array[0] = Ec timestamp, updated each cycle, the reset of header is static
* Channel 1:
*  array[1] = Channel type
*  array[2] = Data start index
*  array[3] = Data element count
*  array[4] = spare..
* Channel 2:
*  array[5] = Channel type
*  array[6] = Data start index
*  array[7] = Data element count
*  array[8] = spare..
*....
*/
void ecmcDAQDataArray::buildArrayHeader(){
  // 4 elements plus first timestamp to first data element, only first element will change in realtime

  size_t dataStartOffset = channelCounter_* 4 + 1;
  firstDataElementIndex_ = dataStartOffset;

  if( nelm_ < dataStartOffset) {
    throw std::runtime_error( "Array to small, header will not fit (array size must be bigger than total data size plus 4*data_channel_count+1)..");
  }

  size_t index = 0;
  buffer_[index] = 0; // Timestamp, will be set in each loop in execute
  index++;

  // Each Data channel takes 4 doubles
  for(std::vector<ecmcDAQDataChannel*>::iterator pDataCh = dataChannels_.begin(); pDataCh != dataChannels_.end(); ++pDataCh) {
    if(!(*pDataCh)) {
      throw std::runtime_error( "Channel empty..");
    }
    // First element: Type
    buffer_[index] = (double)(*pDataCh)->getType();
    index++;
    // Second element: Data start index in array
    buffer_[index] = (double)dataStartOffset;
    index++;
    // Third element: Data element count (size)
    buffer_[index] = (double)(*pDataCh)->getDataElementCount();
    // Prepare data start index for next data item
    dataStartOffset = dataStartOffset + (*pDataCh)->getDataElementCount(); 
    index++;
    // Forth index spare...
    buffer_[index] = -1234567890;
    index++;
  }
}

void ecmcDAQDataArray::execute() {
  
}

void ecmcDAQDataArray::initAsyn() {
  
}



