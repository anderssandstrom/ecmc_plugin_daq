/*************************************************************************\
* Copyright (c) 2024 PSI
* ecmc is distributed subject to a Software License Agreement found
* in file LICENSE that is included with this distribution. 
*
*  ecmcDAQDataChannel.cpp
*
*  Created on: March 1, 2024
*      Author: anders sandstrom
*      Credits to  https://github.com/sgreg/dynamic-loading 
*
\*************************************************************************/

// Needed to get headers in ecmc right...
#define ECMC_IS_PLUGIN

#include <sstream>
#include "ecmcDAQDataChannel.h"

ecmcDAQDataChannel::ecmcDAQDataChannel(int type){
  itemCounter_         = 0;
  type_                = (double) type;
  dataElementCount_    = 0;
  returnedDataCounter_ = 0;
  currItemIndex_       = 0;
  dataSourcesLinked_   = 0;
}

ecmcDAQDataChannel::~ecmcDAQDataChannel() {
}

void  ecmcDAQDataChannel::addDataItem(const char* name, int format) {
  dataItems_.push_back(new ecmcDAQChannelItem(name, (ecmcDAQDataFormat)format));
  itemCounter_++;
}

void ecmcDAQDataChannel::connectToDataSources() {
  if( dataSourcesLinked_ ) {
    return;
  }

  dataElementCount_ = 0;

  for(std::vector<ecmcDAQChannelItem*>::iterator pDataItem = dataItems_.begin(); pDataItem != dataItems_.end(); ++pDataItem) {
    if(!(*pDataItem)) {
      throw std::runtime_error( "Channel empty..");
    }
    (*pDataItem)->connectToSource();
    dataElementCount_ = dataElementCount_ + (*pDataItem)->getDataElementCount();
  }
  printf("ecmcDAQDataChannel::connectToDataSources()::dataElementCount_=%d\n",dataElementCount_);
  dataSourcesLinked_ = 1;
}

size_t ecmcDAQDataChannel::getDataElementCount(){
  return dataElementCount_;
}

double ecmcDAQDataChannel::getType() {
  return type_;
}

double ecmcDAQDataChannel::getData(int first){
  if(first) {
    currItemIndex_ = 0;
  } else {
    first = false;
  }

  if(dataItems_[currItemIndex_]->empty() && currItemIndex_+1 < itemCounter_) {
    // get first index of next dataItem
    first = true;
    currItemIndex_++;
  }

  if(currItemIndex_ >= itemCounter_) {
    printf("No more data here!!!\n");
    return 0;
    //throw std::runtime_error( "Item index out of range");
  }
  
  returnedDataCounter_++;
  return dataItems_[currItemIndex_]->getData(first);
}

bool  ecmcDAQDataChannel::empty(){
  return 1;
  return dataElementCount_>=returnedDataCounter_;
}
