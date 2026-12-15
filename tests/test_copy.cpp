#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <vector>
#include "ecmcDAQDataChannel.h"

static std::map<std::string, ecmcDataItem> sources;
static double period=1;
void* getEcmcDataItem(char* name) { auto i=sources.find(name); return i==sources.end()?nullptr:&i->second; }
double getEcmcSampleTimeMS() { return period; }
static size_t checks=0, cases=0;
static void equal(double a,double b) {
  ++checks;
  if(std::memcmp(&a,&b,sizeof(double))!=0 && !(std::isnan(a)&&std::isnan(b))) {
    std::cerr<<"Mismatch: "<<a<<" vs "<<b<<std::endl; std::abort();
  }
}
template<class T> static void testType(ecmcEcDataType type,const std::vector<T>& values) {
  for(size_t count:{1u,2u,7u,100u,257u}) for(int format=0;format<4;++format) for(int old=0;old<2;++old) {
    ++cases;
    std::vector<T> data(count),alternate(count);
    sources["item"].info={reinterpret_cast<uint8_t*>(data.data()),sizeof(T),count*sizeof(T),type};
    ecmcDAQChannelItem ref("item",static_cast<ecmcDAQDataFormat>(format),old),opt("item",static_cast<ecmcDAQDataFormat>(format),old);
    ref.connectToSource(); opt.connectToSource();
    std::vector<double> out(count+2,-12345);
    for(size_t cycle=0;cycle<8;++cycle) {
      auto& live=cycle%2?alternate:data;
      for(size_t i=0;i<count;++i) live[i]=values[(i+cycle*3)%values.size()];
      sources["item"].info.data=reinterpret_cast<uint8_t*>(live.data());
      if(cycle==3||cycle==4) continue;
      ref.resetIndex(1); opt.copyTo(out.data()+1);
      equal(out.front(),-12345); equal(out.back(),-12345);
      for(size_t i=0;i<count;++i) equal(out[i+1],ref.getData());
      equal(opt.dataOld_,ref.dataOld_);
      if(!opt.empty()||!ref.empty()) std::abort();
    }
  }
}
template<class T> static std::vector<T> integers() {
  return {T(0),T(1),T(7),T(42),std::numeric_limits<T>::min(),std::numeric_limits<T>::max(),T(-1)};
}
static void mixedChannel() {
  ++cases;
  std::array<int16_t,100> a{}; std::array<double,7> b{}; std::array<uint64_t,2> t{};
  sources["a"].info={reinterpret_cast<uint8_t*>(a.data()),sizeof(a[0]),a.size()*sizeof(a[0]),ECMC_EC_S16};
  sources["b"].info={reinterpret_cast<uint8_t*>(b.data()),sizeof(b[0]),b.size()*sizeof(b[0]),ECMC_EC_F64};
  sources["t"].info={reinterpret_cast<uint8_t*>(t.data()),sizeof(t[0]),t.size()*sizeof(t[0]),ECMC_EC_U64};
  ecmcDAQDataChannel ref(100),opt(100);
  for(auto* ch:{&ref,&opt}) {
    ch->addDataItem("a",0,0); ch->addDataItem("b",0,1); ch->addDataItem("t",2,0); ch->addDataItem("a",0,1);
    ch->connectToDataSources(); ch->validate();
  }
  if(opt.getDataElementCount()!=209) std::abort();
  std::vector<double> out(211,-12345);
  for(int cycle=0;cycle<12;++cycle) {
    for(size_t i=0;i<a.size();++i) a[i]=int(i)-50+cycle;
    for(size_t i=0;i<b.size();++i) b[i]=cycle+i*.125;
    t={4294967296000ULL-2000+uint64_t(cycle)*1000,4294967296000ULL+uint64_t(cycle)*1000};
    opt.copyTo(out.data()+1);
    for(size_t i=0;i<209;++i) equal(out[i+1],ref.getData(i==0));
    equal(out.front(),-12345); equal(out.back(),-12345);
    if(!opt.empty()||!ref.empty()) std::abort();
  }
}
int main() {
  for(double p:{0.5,1.,2.}) {
    period=p;
    for(auto type:{ECMC_EC_B1,ECMC_EC_B2,ECMC_EC_B3,ECMC_EC_B4,ECMC_EC_U8}) testType<uint8_t>(type,integers<uint8_t>());
    testType<int8_t>(ECMC_EC_S8,integers<int8_t>());
    testType<uint16_t>(ECMC_EC_U16,integers<uint16_t>());
    testType<int16_t>(ECMC_EC_S16,integers<int16_t>());
    testType<uint32_t>(ECMC_EC_U32,integers<uint32_t>());
    testType<int32_t>(ECMC_EC_S32,integers<int32_t>());
    testType<uint64_t>(ECMC_EC_U64,{0,1,999,1000,4294967295999ULL,4294967296000ULL,9007199254740993ULL,UINT64_MAX});
    testType<int64_t>(ECMC_EC_S64,integers<int64_t>());
    testType<float>(ECMC_EC_F32,{0.f,-0.f,1.25f,-42.5f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()});
    testType<double>(ECMC_EC_F64,{0.,-0.,1.25,-42.5,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()});
    mixedChannel();
  }
  std::cout<<"PASS: "<<cases<<" cases, "<<checks<<" waveform/state comparisons\n";
}
