#pragma once
#include <stdint.h>
#include <stddef.h>
#include "J1979Validation.h"
namespace automatic {
// One extra scan per recording if the initial inventory was empty. A probe
// timeout leaves this armed for a later validated polling response.
class StartupDiscoveryRecovery {
  enum State { Initial, Waiting, Done } state=Initial;
public:
  bool finishScan(size_t responders){
    state=(state==Initial && responders==0)?Waiting:Done;
    return state==Waiting;
  }
  bool onPositiveReply(){
    if(state!=Waiting)return false;
    state=Done;
    return true;
  }
};

// Relative to the first discovery. Coalesce missed checks after a long round pause.
class InventoryTimer {
  uint32_t origin=0,next=1000;
public:
  void begin(uint32_t now){origin=now;next=1000;}
  bool due(uint32_t now){
    const uint32_t elapsed=now-origin;
    if(elapsed<next)return false;
    if(elapsed<3000)next=3000;
    else if(elapsed<5000)next=5000;
    else {origin=now;next=60000;}
    return true;
  }
};

// Up to eight ECUs per scan; Mode 02 maps are for freeze frame 00.
class Discovery {
public:
  enum Support { Unknown, Unsupported, Supported, NotApplicable };
  enum class Snapshot { Unknown, Empty, Saved };
  struct Ecu { Snapshot snapshot=Snapshot::Unknown; uint32_t id=0;uint32_t maps[4][8]={};uint8_t known[4]={}; };
  Ecu ecus[8];size_t count=0;bool overflow=false;
private:
  unsigned modeIndex=0,range=0,attempt=0;bool active=false,liveOnly=false;
  bool checkingSnapshot=false, refreshingSnapshotMaps=false;
  bool retryPass=false,inventory=false,expanded=false;
  size_t originalCount=0;
  uint16_t remainingModes=0;
  static uint8_t modeAt(unsigned i){const uint8_t modes[]={1,2,6,9};return modes[i];}
  bool nextRetry(){
    for(unsigned i=0;i<4;++i){
      const uint16_t bit=uint16_t(1u<<modeAt(i));
      if(!(remainingModes&bit))continue;
      remainingModes&=~bit;
      modeIndex=i;range=attempt=0;active=true;
      return true;
    }
    active=false;return false;
  }
  bool snapshotAnswered()const{
    for(size_t i=0;i<count;++i)if(ecus[i].snapshot!=Snapshot::Unknown)return true;
    return false;
  }
  bool continuation()const{
    for(size_t i=0;i<count;++i)if((ecus[i].known[modeIndex]&(1u<<range))&&(ecus[i].maps[modeIndex][range]&1u))return true;
    return false;
  }
  bool missingExpected()const{
    if(range==0)return false; // One full collection window per service.
    for(size_t i=0;i<count;++i){const auto &e=ecus[i];
      if((e.known[modeIndex]&(1u<<(range-1)))&&(e.maps[modeIndex][range-1]&1u)&&!(e.known[modeIndex]&(1u<<range)))return true;
    }
    return false;
  }
public:
  void begin(bool liveDataOnly=false){*this=Discovery();active=true;liveOnly=liveDataOnly;}
  bool busy()const{return active;}
  // Reuse the full-window base request as the first step of a refresh.
  // Retain prior maps so a silent responder cannot erase known support.
  void checkInventory(){
    originalCount=count;inventory=active=true;expanded=false;
    modeIndex=range=attempt=remainingModes=0;
    retryPass=liveOnly=checkingSnapshot=refreshingSnapshotMaps=false;
  }
  bool checkingInventory()const{return inventory;}
  bool expandedInventory()const{return expanded;}
  // Bit N selects service N. Run once after the first pass, before filtering.
  // An all-zero bitmap is valid evidence. Silence from an individual ECU
  // does not invalidate a service that another ECU successfully answered.
  bool retryMissingModes(uint16_t requested){
    if(active||retryPass||!count||liveOnly)return false;
    for(unsigned m=0;m<4;++m){
      const uint16_t bit=uint16_t(1u<<modeAt(m));
      if(!(requested&bit))continue;
      bool answered=false;
      for(size_t i=0;i<count;++i)if(ecus[i].known[m]&1u){answered=true;break;}
      if(!answered)remainingModes|=bit;
    }
    retryPass=true;
    return nextRetry();
  }
  bool retryingBase()const{return active&&retryPass&&!refreshingSnapshotMaps&&range==0;}
  void refreshSnapshotMaps(){
    modeIndex=1;range=attempt=0;active=true;refreshingSnapshotMaps=true;
    for(size_t i=0;i<count;++i){
      ecus[i].known[1]=0;
      for(auto &map:ecus[i].maps[1])map=0;
    }
  }
  bool refreshingMaps()const{return refreshingSnapshotMaps;}
  bool probingSnapshot()const{return checkingSnapshot;}
  bool allSnapshotsEmpty()const{
    if(!count||overflow)return false;
    for(size_t i=0;i<count;++i)if(ecus[i].snapshot!=Snapshot::Empty)return false;
    return true;
  }
  bool skipEmptySnapshot(const uint8_t *p,size_t n)const{
    return !active && n==3 && p[0]==2 && p[2]==0 && p[1]!=2 && allSnapshotsEmpty();
  }
  unsigned attemptNumber()const{return retryingBase()?2:attempt+1;}
  size_t request(uint8_t *p)const{p[0]=modeAt(modeIndex);p[1]=checkingSnapshot?2:uint8_t(range*32);p[2]=0;return p[0]==2?3:2;}
  bool observe(uint32_t id){
    for(size_t i=0;i<count;++i)if(ecus[i].id==id)return true;
    if(count==8){overflow=true;return false;}
    ecus[count++].id=id;return true;
  }
  bool recordSnapshot(uint32_t id,const uint8_t *p,size_t n){
    if(!p||n!=5||p[0]!=0x42||p[1]!=2||p[2]!=0||!observe(id))return false;
    for(size_t i=0;i<count;++i)if(ecus[i].id==id){
      if(p[3]||p[4])ecus[i].snapshot=Snapshot::Saved;
      else if(ecus[i].snapshot==Snapshot::Unknown)ecus[i].snapshot=Snapshot::Empty;
      return true;
    }
    return false;
  }
  // Only feed validated, fully assembled positive responses from the active exchange.
  bool receive(uint32_t id,const uint8_t *p,size_t n){
    if(!active||!p)return false;
    if(checkingSnapshot)return recordSnapshot(id,p,n);
    unsigned offset=modeAt(modeIndex)==2?3:2;
    if(n!=offset+4||p[0]!=modeAt(modeIndex)+0x40||p[1]!=range*32||(offset==3&&p[2]!=0))return false;
    if(obd::invalidData(obd::validateData(p,n)))return false;
    if(!observe(id))return false;
    size_t i=0;for(;i<count;++i)if(ecus[i].id==id)break;
    uint32_t bits=(uint32_t(p[offset])<<24)|(uint32_t(p[offset+1])<<16)|(uint32_t(p[offset+2])<<8)|p[offset+3];
    // Preserve positive support evidence across retries; never erase it with a partial map.
    ecus[i].maps[modeIndex][range]|=bits;ecus[i].known[modeIndex]|=uint8_t(1u<<range);return true;
  }
  void finishTransaction(){
    if(!active)return;
    if(inventory&&!expanded){
      if(count==originalCount){active=inventory=false;return;}
      expanded=true;
    }
    if(modeAt(modeIndex)==2 && range==0 && !refreshingSnapshotMaps && !checkingSnapshot &&
       (!retryPass||!snapshotAnswered())){checkingSnapshot=true;return;}
    checkingSnapshot=false;
    if(attempt==0&&missingExpected()){++attempt;return;}
    attempt=0;
    if(range<7&&continuation()&&!(modeAt(modeIndex)==2&&allSnapshotsEmpty())){++range;return;}
    if(refreshingSnapshotMaps){active=refreshingSnapshotMaps=false;return;}
    if(retryPass){nextRetry();return;}
    range=0;if(++modeIndex==(liveOnly?1u:4u))active=inventory=false;
  }
  Support support(size_t ecu,uint8_t mode,uint8_t pid,uint8_t frame=0)const{
    unsigned m=0;for(;m<4&&modeAt(m)!=mode;++m){}
    if(m==4)return NotApplicable;
    if(ecu>=count||(mode==2&&frame!=0))return Unknown;
    const auto &e=ecus[ecu];
    if(pid==0)return (e.known[m]&1u)?Supported:Unknown;
    unsigned block=(unsigned(pid)-1)/32,bit=32-(unsigned(pid)-block*32);
    if(e.known[m]&(1u<<block))return (e.maps[m][block]&(uint32_t(1)<<bit))?Supported:Unsupported;
    // A known terminal range also rules out later identifiers.
    for(unsigned b=0;b<block;++b)if((e.known[m]&(1u<<b))&&!(e.maps[m][b]&1u))return Unsupported;
    return Unknown;
  }
  // Disable only with explicit negative bitmap evidence from EVERY observed ECU.
  // A silent ECU cannot be inventoried; this result applies to this boot's responders.
  Support requestSupport(const uint8_t *p,size_t n)const {
    if(!p||!n)return Unknown;
    if(p[0]==3||p[0]==7||p[0]==10)return NotApplicable;
    if(!((p[0]==1&&n==2)||(p[0]==2&&n==3)||((p[0]==6||p[0]==9)&&n==2)))return Unknown;
    if(active||overflow||!count)return Unknown;
    bool unknown=false;
    for(size_t i=0;i<count;++i){
      Support result=support(i,p[0],p[1],n>2?p[2]:0);
      if(result==Supported)return Supported;
      if(result!=Unsupported)unknown=true;
    }
    return unknown?Unknown:Unsupported;
  }
  // Early completion only when every discovered ECU has a known support answer.
  // Unknown support / no bitmap / overflow keeps the full collection window.
  size_t expected(const uint8_t *p,size_t n,uint32_t *ids,bool includeUncertain=false)const {
    if(overflow||!count||!p||!n)return 0;
    if(active){
      // Each service's base-map request retains its full collection window:
      // a service may expose responders absent from other services.
      if(!range||n!=(modeAt(modeIndex)==2?3u:2u)||p[0]!=modeAt(modeIndex)||
         p[1]!=range*32||(n==3&&p[2]!=0))return 0;
      size_t used=0;
      for(size_t i=0;i<count;++i){
        // The preceding bitmap advertises whether this ECU supports the
        // next map. Missing evidence must not permit early completion.
        const auto status=support(i,p[0],p[1],n==3?p[2]:0);
        if(status==Unknown||status==NotApplicable)return 0;
        if(status==Supported)ids[used++]=ecus[i].id;
      }
      return used;
    }
    if(n<2){
      if(!includeUncertain)return 0;
      for(size_t i=0;i<count;++i)ids[i]=ecus[i].id;
      return count;
    }
    size_t used=0;
    for(size_t i=0;i<count;++i){
      if(n==3&&p[0]==2&&p[1]!=2&&p[2]==0&&ecus[i].snapshot==Snapshot::Empty)continue;
      auto status=support(i,p[0],p[1],n>2?p[2]:0);
      if((status==Unknown||status==NotApplicable)&&!includeUncertain)return 0;
      if(status!=Unsupported)ids[used++]=ecus[i].id;
    }return used;
  }
  static const char *name(Support s){switch(s){case Supported:return "SUPPORTED";case Unsupported:return "UNSUPPORTED";case NotApplicable:return "NO_PID_BITMAP";default:return "UNKNOWN";}}
};
}
