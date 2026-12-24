#pragma once
#include <stdint.h>

namespace recovery {
// Warm-reset state only. Accept a record exclusively on watchdog restart.
// The active record contains no request, payload, button or clear-fault state.
struct Record {
  uint32_t fingerprint, latest, packed, check;
};
enum class Action { Menu, Resume, Blocked, Invalid };

struct Session {
  uint32_t fingerprint=0, index=0, latest=0, gap=0, count=0;
  bool passive=false;

  static uint32_t checksum(const Record &r){
    uint32_t crc=0xffffffffu;
    const uint32_t words[]={0x534B4501u,r.fingerprint,r.latest,r.packed};
    for(uint32_t word:words){
      crc^=word;
      for(unsigned i=0;i<32;++i)crc=(crc>>1)^((crc&1)?0xedb88320u:0u);
    }
    return (~crc)|1u; // zero is the invalid/inactive marker
  }

  Record encode() const {
    // 20 bits file number, 1 mode, 2 count, 9 seconds between last two resets.
    Record r={fingerprint,latest,index|(uint32_t(passive)<<20)|(count<<21)|(gap<<23),0};
    r.check=checksum(r);
    return r;
  }

  bool verified(const Record &actual) const {
    const Record expected=encode();
    return index && actual.check && actual.check==expected.check &&
           actual.fingerprint==expected.fingerprint &&
           actual.latest==expected.latest && actual.packed==expected.packed;
  }

  Action boot(bool watchdog,const Record &r,uint32_t now){
    *this=Session();
    if(!watchdog||!r.check)return Action::Menu;
    if(r.check!=checksum(r))return Action::Invalid;
    Session previous;
    previous.fingerprint=r.fingerprint;
    previous.index=r.packed&0xfffffu;
    previous.passive=(r.packed>>20)&1u;
    previous.count=(r.packed>>21)&3u;
    previous.gap=r.packed>>23;
    previous.latest=r.latest;
    if(!previous.index||previous.index>=1000000||previous.count>2||
       previous.gap>300||(previous.count<2&&previous.gap)||
       (previous.count&&now<previous.latest))return Action::Invalid;
    const uint32_t elapsed=now-previous.latest;
    // Sliding window, inclusive at 300 seconds. Never anchor to a fixed bucket.
    if(previous.count==2&&elapsed<=300-previous.gap)return Action::Blocked;
    *this=previous;
    gap=(previous.count&&elapsed<=300)?elapsed:0;
    count=(previous.count&&elapsed<=300)?2:1;
    latest=now;
    return Action::Resume;
  }

  bool matches(bool can,uint32_t hash)const{
    return index&&passive==can&&fingerprint==hash;
  }
};
}
