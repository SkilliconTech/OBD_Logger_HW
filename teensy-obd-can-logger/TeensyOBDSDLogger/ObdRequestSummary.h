#pragma once
#include "Config.h"
#include "Discovery.h"

namespace automatic {
// The last completed filter pass and the whole run have different lifetimes.
// Manual lists have stable slots. Generated lists can reorder after rediscovery.
struct ObdRequestSummary {
  unsigned entries=0,supported=0,unsupported=0,unknown=0,noMap=0,enabled=0;
  bool filtered=false,active=false,timedOut=false;
  uint8_t seen[128]={};
  unsigned unique=0;
  uint32_t total=0,positive=0,negative=0,timeouts=0,missing=0,cancelled=0;

  void snapshot(const Config &cfg,const Discovery &scan){
    entries=unsigned(cfg.count);
    supported=unsupported=unknown=noMap=enabled=0;
    for(size_t i=0;i<cfg.count;++i){
      const Job &j=cfg.jobs[i];
      switch(scan.requestSupport(j.bytes,j.length)){
        case Discovery::Supported: ++supported;break;
        case Discovery::Unsupported: ++unsupported;break;
        case Discovery::Unknown: ++unknown;break;
        case Discovery::NotApplicable: ++noMap;break;
      }
      if(j.enabled)++enabled;
    }
    filtered=true;
  }

  void submitted(const Config &cfg,size_t index){
    size_t key=index;
    if(cfg.automaticRequests){
      const auto &b=cfg.jobs[index].bytes;
      unsigned group=b[0]==1?0:b[0]==2?1:b[0]==6?2:3;
      key=group*256+b[1];
    }
    uint8_t mask=uint8_t(1u<<(key%8));
    if(!(seen[key/8]&mask)){seen[key/8]|=mask;++unique;}
    ++total;active=true;timedOut=false;
  }

  void event(const char *kind){
    if(!active)return;
    if(!strcmp(kind,"POSITIVE"))++positive;
    else if(!strcmp(kind,"NEGATIVE"))++negative;
    else if(!strcmp(kind,"CANCELLED")){++cancelled;active=false;}
    else if(!strcmp(kind,"REQUEST_END"))active=false;
    else {
      bool absent=!strcmp(kind,"EXPECTED_RESPONSE_MISSING");
      if(absent)++missing;
      if(!timedOut&&(absent||!strcmp(kind,"NO_RESPONSE_TIMEOUT")||
          !strcmp(kind,"ISOTP_TIMEOUT")||!strcmp(kind,"RESPONSE_DEADLINE"))){
        ++timeouts;timedOut=true;
      }
    }
  }

  bool format(char *out,size_t capacity,const Config &cfg)const{
    char selection[360];
    int n;
    if(filtered){
      n=snprintf(selection,sizeof selection,
        "Last completed filter pass\n%s requests : %u\nConfirmed supported : %u\n"
        "Confirmed unsupported : %u\nUnknown support : %u\nNo support bitmap : %u\n"
        "Enabled for polling : %u\nSkipped requests : %u\n",
        cfg.automaticRequests?"Generated":"Configured",entries,supported,unsupported,
        unknown,noMap,enabled,entries-enabled);
    }else{
      n=snprintf(selection,sizeof selection,"%s requests : %u\nSupport and polling selection : not finalized\n",
        cfg.automaticRequests?"Generated":"Configured",unsigned(cfg.count));
    }
    if(n<0||size_t(n)>=sizeof selection)return false;
    n=snprintf(out,capacity,
      "\n========== OBD REQUEST SUMMARY ==========\n%s"
      "Scheduled polling only, entire run\nUnique requests submitted : %u\nTotal requests submitted : %lu\n"
      "Positive ECU responses : %lu\nNegative ECU responses : %lu\n"
      "Requests with timeouts : %lu\nMissing expected ECU replies : %lu\n"
      "Cancelled requests : %lu\n=========================================\n",
      selection,unique,(unsigned long)total,(unsigned long)positive,(unsigned long)negative,
      (unsigned long)timeouts,(unsigned long)missing,(unsigned long)cancelled);
    return n>=0&&size_t(n)<capacity;
  }
};
static_assert(MAX_CONFIG_REQUESTS<=1024,"Increase request summary bitmap");
}
