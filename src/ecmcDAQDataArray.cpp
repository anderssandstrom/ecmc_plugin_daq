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
  buffer_ = new double [nelm];
  memset(buffer_,0,sizeof(buffer_))
  nelm_   = nelm;
  channelCounter_ = 0;
}

ecmcDAQDataArray::~ecmcDAQDataArray() {

}

void  ecmcDAQDataArray::addDataItem(int type) {
  dataChannels_.push_back(new ecmcDAQDataChannel(type);  
  channelCounter_++;
}

void ecmcDAQDataArray::connectToDataSources() {
  if( dataSourceLinked_ ) {
    return;
  }

  for(std::vector<ecmcDAQDataChannel*>::iterator pDataCh = dataChannels_.begin(); pDataCh != dataChannels_.end(); ++pDataCh) {
    if(!(*pDataCh)) {
      throw std::runtime_error( "Channel empty..");
    }
    (*pDataCh)->connectToSources();
  }

  // Register asyn parameters
  initAsyn();

  dataSourceLinked_ = 1;
}

// Prepare header first in array 4 elements per channel.
void ecmcDAQDataArray::buildArrayHeader(){
  size_t index = 0;
  size_t dataStartOffset=channelCounter_* 4 + 1;  //4 elements plus first timestamp
  buffer_[index] = 0; // Timestamp, will be set in each loop in execute
  index++;
  // Each Data channel takes 4 doubles
  for(std::vector<ecmcDAQDataChannel*>::iterator pDataCh = dataChannels_.begin(); pDataCh != dataChannels_.end(); ++pDataCh) {
    if(!(*pDataCh)) {
      throw std::runtime_error( "Channel empty..");
    }
    // 4 elements per channel
    // First element: Type 
    buffer_[index] = (double)(*pDataCh)->getType();
    index++;
    // Second element: data start index
    buffer_[index] = (double)dataStartOffset;
    index++;
    // Third element: data start index
    buffer_[index] = (double)(*pDataCh)->getElementCount();
    // Prepare data start index for next data item
    dataStartOffset = dataStartOffset + (*pDataCh)->getElementCount(); 
    index++;
    // Forth index spare...
    buffer_[index] = 0;
    index++;
  }
}

void ecmcDAQDataArray::execute() {

}



