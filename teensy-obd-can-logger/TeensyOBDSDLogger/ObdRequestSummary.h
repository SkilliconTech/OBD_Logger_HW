#pragma once
#include "Config.h"
#include "Discovery.h"

namespace automatic {
// The last completed filter pass and the whole run have different lifetimes.
// Manual lists have stable slots. Generated lists can reorder after rediscovery.
struct ObdRequestSummary {
  unsigned entries=0,supported=0,unsupported=0,unknown=0,noMap=0,enabled=0;
  bool filtered=false,active=false,timedOut=false;
  uint8_t seen[128]={},unknownKeys[128]={},confirmedKeys[128]={};
  size_t activeKey=0;
  unsigned pollingConfirmed=0,confirmationCount=0;
  static constexpr unsigned responderLimit=8;
  uint32_t responders[1024][responderLimit]={};
  uint8_t responderCount[1024]={},incomplete[128]={};

  static size_t requestKey(const Config &cfg,size_t index){
    if(!cfg.automaticRequests)return index;
    const auto &b=cfg.jobs[index].bytes;
    unsigned group=b[0]==1?0:b[0]==2?1:b[0]==6?2:3;
    return group*256+b[1];
  }
  static bool has(const uint8_t *bits,size_t key){
    return bits[key/8] & (1u<<(key%8));
  }
  static void mark(uint8_t *bits,size_t key){
    bits[key/8]|=uint8_t(1u<<(key%8));
  }
  unsigned unique=0;
  uint32_t total=0,positive=0,negative=0,timeouts=0,missing=0,cancelled=0;

  void snapshot(const Config &cfg,const Discovery &scan){
    entries=unsigned(cfg.count);
    supported=unsupported=unknown=noMap=enabled=pollingConfirmed=0;
    // Keep evidence for this run across map refreshes, but count each job once.
    memset(unknownKeys,0,sizeof unknownKeys);
    for(size_t i=0;i<cfg.count;++i){
      const Job &j=cfg.jobs[i];
      switch(scan.requestSupport(j.bytes,j.length)){
        case Discovery::Supported: ++supported;break;
        case Discovery::Unsupported: ++unsupported;break;
        case Discovery::Unknown:{
          const size_t key=requestKey(cfg,i);
          mark(unknownKeys,key);
          if(has(confirmedKeys,key)){++supported;++pollingConfirmed;}
          else ++unknown;
          break;
        }
        case Discovery::NotApplicable: ++noMap;break;
      }
      if(j.enabled)++enabled;
    }
    filtered=true;
  }

  void submitted(const Config &cfg,size_t index){
    activeKey=requestKey(cfg,index);
    if(!has(seen,activeKey)){mark(seen,activeKey);++unique;}
    ++total;active=true;timedOut=false;
  }

  // True once per distinct (confirmed request, replying ECU) in this run.
  bool event(const char *kind,uint32_t ecu=0){
    if(!active)return false;
    if(!strcmp(kind,"POSITIVE")){
      ++positive;
      // DiagnosticCore emits POSITIVE only after matching and payload checks.
      if(!has(confirmedKeys,activeKey)){
        if(!has(unknownKeys,activeKey))return false;
        mark(confirmedKeys,activeKey);
        ++confirmationCount;
        --unknown;++supported;++pollingConfirmed;
      }
      // Keep collecting after a refreshed discovery map confirms the same PID.
      auto &count=responderCount[activeKey];
      auto &ids=responders[activeKey];
      for(unsigned i=0;i<count;++i)if(ids[i]==ecu)return false;
      if(count==responderLimit){mark(incomplete,activeKey);return false;}
      ids[count++]=ecu;
      return true;
    }
    else if(!strcmp(kind,"TOO_MANY_RESPONDERS"))mark(incomplete,activeKey);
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
    return false;
  }

  // Manual requests retain their exact frame number. Automatic keys encode
  // mode and identifier, so the table survives reorder/removal on rediscovery.
  bool confirmationLine(char *out,size_t capacity,const Config &cfg,size_t key,bool immediate)const{
    if(key>=1024||!has(confirmedKeys,key))return false;
    const unsigned modes[]={1,2,6,9};
    unsigned mode=cfg.automaticRequests?modes[key/256]:cfg.jobs[key].bytes[0];
    unsigned pid=cfg.automaticRequests?key%256:cfg.jobs[key].bytes[1];
    char frame[3]="--";
    if(mode==2)snprintf(frame,sizeof frame,"%02X",cfg.automaticRequests?0u:unsigned(cfg.jobs[key].bytes[2]));
    const unsigned count=responderCount[key];
    if(!count)return false;
    const int width=cfg.address.extended?8:3;
    if(immediate){
      int n=snprintf(out,capacity,"PID_CONFIRMED Mode=%02X PID=%02X Frame=%s ECU=%0*lX %s\n",
        mode,pid,frame,width,(unsigned long)responders[key][count-1],
        count==1?"UNKNOWN -> SUPPORTED":"ADDITIONAL RESPONDER");
      return n>=0&&size_t(n)<capacity;
    }
    char ids[responderLimit*10+1];
    size_t used=0;
    for(unsigned i=0;i<count;++i){
      int n=snprintf(ids+used,sizeof ids-used,"%s%0*lX",i?", ":"",width,(unsigned long)responders[key][i]);
      if(n<0||size_t(n)>=sizeof ids-used)return false;
      used+=size_t(n);
    }
    int n=snprintf(out,capacity,"%02X    %02X    %s     %s%s  UNKNOWN -> SUPPORTED\n",
      mode,pid,frame,ids,has(incomplete,key)?" [INCOMPLETE]":"");
    return n>=0&&size_t(n)<capacity;
  }

  bool writeFinal(const Config &cfg,void (*write)(const char *,size_t))const{
    char report[768],line[160];
    if(!format(report,sizeof report,cfg))return false;
    // Reserve both sections together before the first fragment for file rotation.
    write(report,strlen(report)+224+confirmationCount*sizeof line);
    write("\n======= PIDs CONFIRMED DURING POLLING =======\n"
          "Mode  PID   Frame  Responding ECU IDs  Change\n",0);
    for(size_t key=0;key<1024;++key){
      if(!has(confirmedKeys,key))continue;
      if(!confirmationLine(line,sizeof line,cfg,key,false))return false;
      write(line,0);
    }
    snprintf(line,sizeof line,"Total newly confirmed requests : %u\n=============================================\n",confirmationCount);
    write(line,0);
    return true;
  }

  bool format(char *out,size_t capacity,const Config &cfg)const{
    char selection[360];
    int n;
    if(filtered){
      n=snprintf(selection,sizeof selection,
        "Support after discovery and polling\n%s requests : %u\n"
        "Supported during discovery : %u\nConfirmed during polling : %u\n"
        "Total confirmed supported : %u\n"
        "Confirmed unsupported : %u\nUnknown support : %u\nNo support bitmap : %u\n"
        "Enabled for polling : %u\nSkipped requests : %u\n",
        cfg.automaticRequests?"Generated":"Configured",entries,supported-pollingConfirmed,
        pollingConfirmed,supported,unsupported,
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
