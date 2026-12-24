#pragma once
#include "RecordingRecovery.h"
#include <util/atomic.h>

namespace recovery {
class RecordingGuard {
  Session session;
  bool armed=false,enabled=false,fast=false;
  uint32_t serviced=0;
  void store(){
    const Record r=session.encode();
    SNVS_LPGPR3=0;
    SNVS_LPGPR0=r.fingerprint;
    SNVS_LPGPR1=r.latest;
    SNVS_LPGPR2=r.packed;
    SNVS_LPGPR3=r.check;
    asm volatile("dsb" ::: "memory");
  }
  void kick(){
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
      WDOG1_WSR=0x5555;
      WDOG1_WSR=0xAAAA;
    }
    serviced=millis();
  }
  void setTimeout(bool recording){
    // WDOG1 cannot be turned off after enable. Use its maximum timeout outside
    // recording for slow host transfers. No recovery token exists in that state.
    if(enabled&&fast==recording)return;
    fast=recording;
    WDOG1_WMCR=0;
    WDOG1_WCR=WDOG_WCR_WT(recording?23:255)|WDOG_WCR_WDA|WDOG_WCR_SRS|WDOG_WCR_WDE;
    enabled=true;
    kick();
  }
public:
  Action boot(){
    CCM_CCGR3|=CCM_CCGR3_WDOG1(3);
    const uint32_t reason=SRC_SRSR;
    SRC_SRSR=reason; // acknowledge sticky reset flags before the next run
    const Record r={SNVS_LPGPR0,SNVS_LPGPR1,SNVS_LPGPR2,SNVS_LPGPR3};
    const bool timeout=(reason&0x1ffu)==SRC_SRSR_WDOG_RST_B;
    const Action action=session.boot(timeout,r,Teensy3Clock.get());
    if(action==Action::Resume){
      armed=true;
      store(); // count this boot before SD/OLED initialization can hang again
      setTimeout(true);
    }else SNVS_LPGPR3=0;
    return action;
  }
  void start(bool can,uint32_t hash,uint32_t file){
    session.passive=can;session.fingerprint=hash;session.index=file;
    armed=true;store();setTimeout(true);
  }
  void rotated(uint32_t file){
    if(armed){session.index=file;store();}
  }
  const Session &previous()const{return session;}
  void cancel(){
    if(!armed)return;
    SNVS_LPGPR3=0;
    asm volatile("dsb" ::: "memory");
    armed=false;
    setTimeout(false);
  }
  void service(){
    if(enabled&&uint32_t(millis()-serviced)>=250)kick();
  }
};
}
