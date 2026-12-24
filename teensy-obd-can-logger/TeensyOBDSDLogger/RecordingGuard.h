#pragma once
#include "RecordingRecovery.h"
#include <util/atomic.h>

namespace recovery {
// One cache line in RAM2, outside the startup zero-fill range. No constructor
// or initializer. A power cycle or ordinary reset never resumes this record.
struct alignas(32) WarmSlot {
  Record record;
  uint32_t reserved[4];
};
static_assert(sizeof(WarmSlot)==32,"Recovery must own a complete cache line");
DMAMEM static WarmSlot warmSlot;

class RecordingGuard {
  Session session;
  enum class Phase { Idle, Initializing, Recording };
  Phase phase=Phase::Idle;
  bool armed=false,enabled=false;
  uint32_t serviced=0;
  static Record readBack(){
    arm_dcache_delete(&warmSlot,sizeof warmSlot);
    return warmSlot.record;
  }
  static void clearSlot(){
    warmSlot.record.check=0;
    arm_dcache_flush_delete(&warmSlot,sizeof warmSlot);
  }
  bool store(){
    // Invalidate the old record before replacing it. A torn record must never
    // authorize resume with stale mode, file number or reset count.
    clearSlot();
    warmSlot.record=session.encode();
    arm_dcache_flush_delete(&warmSlot,sizeof warmSlot);
    if(session.verified(readBack()))return true;
    clearSlot();
    return false;
  }
  void kick(){
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
      WDOG1_WSR=0x5555;
      WDOG1_WSR=0xAAAA;
    }
    serviced=millis();
  }
  void setTimeout(Phase next){
    // WDOG1 cannot be turned off after enable. Use its maximum timeout outside
    // recording for slow host transfers. No recovery token exists in that state.
    if(enabled&&phase==next)return;
    phase=next;
    // WDOG1 WT encodes half seconds minus one. Keep slow USB transfers at 128 s.
    const unsigned seconds=next==Phase::Recording?3u:next==Phase::Initializing?6u:128u;
    WDOG1_WMCR=0;
    WDOG1_WCR=WDOG_WCR_WT((seconds*2u-1u))|WDOG_WCR_WDA|WDOG_WCR_SRS|WDOG_WCR_WDE;
    enabled=true;
    kick();
  }
public:
  Action boot(){
    CCM_CCGR3|=CCM_CCGR3_WDOG1(3);
    const uint32_t reason=SRC_SRSR;
    SRC_SRSR=reason; // acknowledge sticky reset flags before the next run
    const Record r=readBack();
    const bool timeout=(reason&0x1ffu)==SRC_SRSR_WDOG_RST_B;
    const Action action=session.boot(timeout,r,Teensy3Clock.get());
    if(action==Action::Resume){
      if(!store())return Action::Invalid;
      armed=true; // count this boot before SD/OLED initialization can hang again
      setTimeout(Phase::Initializing);
    }else clearSlot();
    return action;
  }
  bool start(bool can,uint32_t hash,uint32_t file){
    session.passive=can;session.fingerprint=hash;session.index=file;
    if(!store()){cancel();return false;}
    armed=true; // Keep the recovery budget through controller initialization.
    return true;
  }
  void recordingReady(){if(armed)setTimeout(Phase::Recording);}
  bool rotated(uint32_t file){
    if(!armed)return true; // final drain after cancellation
    session.index=file;
    if(store())return true;
    cancel();
    return false;
  }
  bool verified()const{return armed && session.verified(readBack());}
  uint32_t marker()const{return readBack().check;}
  const Session &previous()const{return session;}
  void cancel(){
    if(!armed)return;
    clearSlot();
    armed=false;
    setTimeout(Phase::Idle);
  }
  void service(){
    if(enabled&&uint32_t(millis()-serviced)>=250)kick();
  }
};
}
