#include "../TeensyOBDSDLogger/ObdRequestSummary.h"
#include <cassert>
#include <cstdio>
#include <string>
static std::string output;
static size_t reserved;
static void collect(const char *line,size_t bytes){
  if(output.empty())reserved=bytes;
  else assert(bytes==0);
  output+=line;
  assert(output.size()<=reserved);
}
using namespace automatic;
int main(){
  Config cfg; Discovery scan; ObdRequestSummary s;
  char out[768];
  cfg.count=4;
  assert(s.format(out,sizeof out,cfg)&&strstr(out,"not finalized"));
  scan.count=2;
  scan.ecus[0].known[0]=scan.ecus[1].known[0]=1;
  scan.ecus[0].maps[0][0]=0x80000000u;
  const char *requests[]={"01 01","01 02","09 02","03"};
  for(unsigned i=0;i<4;++i)assert(obd::parseHex(requests[i],cfg.jobs[i].bytes,3,cfg.jobs[i].length));
  cfg.jobs[1].enabled=false;
  s.snapshot(cfg,scan);
  assert(s.supported==1&&s.unsupported==1&&s.unknown==1&&s.noMap==1&&s.enabled==3);
  assert(s.writeFinal(cfg,collect)&&output.find("Total newly confirmed requests : 0")!=std::string::npos);
  assert(!s.event("POSITIVE",0x7E8));s.event("NO_RESPONSE_TIMEOUT");
  s.submitted(cfg,0);s.event("RESPONSE_PENDING");s.event("POSITIVE");s.event("NEGATIVE");s.event("REQUEST_END");
  s.submitted(cfg,0);s.event("NO_RESPONSE_TIMEOUT");s.event("EXPECTED_RESPONSE_MISSING");s.event("EXPECTED_RESPONSE_MISSING");s.event("REQUEST_END");
  s.submitted(cfg,2);assert(s.event("POSITIVE",0x7E8));
  char detail[96];
  assert(s.confirmationLine(detail,sizeof detail,cfg,s.activeKey,true));
  assert(strstr(detail,"PID_CONFIRMED Mode=09 PID=02 Frame=-- ECU=7E8 UNKNOWN -> SUPPORTED"));
  s.event("ISOTP_TIMEOUT");s.event("RESPONSE_DEADLINE");s.event("REQUEST_END");
  s.submitted(cfg,3);s.event("CANCELLED");s.event("NEGATIVE");
  assert(s.unique==3&&s.total==4&&s.positive==2&&s.negative==1&&s.timeouts==2&&s.missing==2&&s.cancelled==1);
  assert(s.format(out,sizeof out,cfg)&&strstr(out,"Skipped requests : 1")&&strstr(out,"Total requests submitted : 4"));
  char tiny[8];assert(!s.format(tiny,sizeof tiny,cfg));
  assert(s.supported==2&&s.pollingConfirmed==1&&s.unknown==0);
  assert(strstr(out,"Supported during discovery : 1")&&strstr(out,"Confirmed during polling : 1"));
  assert(strstr(out,"Total confirmed supported : 2")&&strstr(out,"Unknown support : 0"));
  s.snapshot(cfg,scan);
  s.submitted(cfg,2);assert(s.event("POSITIVE",0x7E9));
  assert(s.confirmationLine(detail,sizeof detail,cfg,s.activeKey,true));
  assert(strstr(detail,"ECU=7E9 ADDITIONAL RESPONDER"));
  assert(!s.event("POSITIVE",0x7E8));assert(!s.event("POSITIVE",0x7E9));
  assert(s.event("POSITIVE",0x7EA));assert(!s.event("NEGATIVE",0x7EB));s.event("REQUEST_END");
  s.submitted(cfg,3);s.event("POSITIVE");s.event("REQUEST_END");
  assert(s.supported==2&&s.pollingConfirmed==1&&s.unknown==0&&s.noMap==1);
  scan.ecus[0].known[3]=1;scan.ecus[0].maps[3][0]=0x40000000u;
  s.snapshot(cfg,scan);
  assert(s.supported==2&&s.pollingConfirmed==0&&s.unknown==0);
  output.clear();assert(s.writeFinal(cfg,collect));
  assert(s.confirmationCount==1&&output.find("7E8, 7E9, 7EA  UNKNOWN -> SUPPORTED")!=std::string::npos);
  assert(output.find("7EB")==std::string::npos);
  s.submitted(cfg,2);assert(!s.event("POSITIVE",0x7E9));assert(s.event("POSITIVE",0x7EC));
  assert(s.confirmationCount==1&&s.pollingConfirmed==0&&s.responderCount[2]==4);
  s.event("REQUEST_END");
  scan=Discovery();s=ObdRequestSummary();s.snapshot(cfg,scan);
  assert(s.unknown==3&&s.supported==0);
  s.submitted(cfg,0);s.event("RESPONSE_PENDING");s.event("NEGATIVE");s.event("REQUEST_END");
  s.submitted(cfg,1);s.event("UNMATCHED_PAYLOAD");s.event("NO_RESPONSE_TIMEOUT");s.event("REQUEST_END");
  s.event("POSITIVE");
  assert(s.unknown==3&&s.pollingConfirmed==0);
  s.submitted(cfg,0);s.event("POSITIVE");s.event("EXPECTED_RESPONSE_MISSING");s.event("REQUEST_END");
  assert(s.supported==1&&s.unknown==2&&s.pollingConfirmed==1);
  s=ObdRequestSummary();cfg.count=992;
  for(unsigned i=0;i<992;++i){s.submitted(cfg,i);s.event("REQUEST_END");}
  assert(s.unique==992&&s.total==992);
  for(unsigned i=0;i<992;++i){cfg.jobs[i].length=3;cfg.jobs[i].bytes[0]=2;
    cfg.jobs[i].bytes[1]=uint8_t(i);cfg.jobs[i].bytes[2]=uint8_t(i/256);}
  s.snapshot(cfg,scan);
  cfg.address.extended=true;
  for(unsigned i=0;i<992;++i){
    s.submitted(cfg,i);
    for(unsigned ecu=0;ecu<8;++ecu){
      assert(s.event("POSITIVE",0x18DAF110+ecu));
      assert(!s.event("POSITIVE",0x18DAF110+ecu));
    }
    s.event("REQUEST_END");
  }
  s.submitted(cfg,0);assert(!s.event("POSITIVE",0x18DAF118));s.event("REQUEST_END");
  s.submitted(cfg,1);s.event("TOO_MANY_RESPONDERS");s.event("REQUEST_END");
  output.clear();assert(s.writeFinal(cfg,collect));
  assert(output.find("02    DF    03     18DAF110, 18DAF111, 18DAF112, 18DAF113, 18DAF114, 18DAF115, 18DAF116, 18DAF117  UNKNOWN -> SUPPORTED")!=std::string::npos);
  assert(output.find("Total newly confirmed requests : 992\n")!=std::string::npos);
  size_t rows=0;
  for(size_t pos=0;(pos=output.find("UNKNOWN -> SUPPORTED",pos))!=std::string::npos;++pos)++rows;
  assert(rows==992);
  assert(output.find("18DAF118")==std::string::npos);
  assert(output.find("18DAF117 [INCOMPLETE]")!=std::string::npos);
  assert(s.pollingConfirmed==992&&s.supported==992&&s.unknown==0&&s.format(out,sizeof out,cfg));
  s=ObdRequestSummary();cfg.automaticRequests=true;cfg.count=1;
  cfg.jobs[0].bytes[0]=9;cfg.jobs[0].bytes[1]=255;
  s.submitted(cfg,0);s.event("REQUEST_END");
  s.snapshot(cfg,scan);s.submitted(cfg,0);assert(s.event("POSITIVE",0x18DAF111));s.event("REQUEST_END");
  cfg.count=2;cfg.jobs[1]=cfg.jobs[0];cfg.jobs[0].bytes[0]=6;
  s.snapshot(cfg,scan);s.submitted(cfg,1);
  assert(!s.event("POSITIVE",0x18DAF111));assert(s.event("POSITIVE",0x18DAF112));
  s.event("REQUEST_END");s.submitted(cfg,0);
  assert(s.unknown==1&&s.pollingConfirmed==1&&s.unique==2&&s.total==4&&s.format(out,sizeof out,cfg)&&strstr(out,"Generated requests : 2"));
  output.clear();assert(s.writeFinal(cfg,collect));
  assert(output.find("09    FF    --     18DAF111, 18DAF112")!=std::string::npos);
  puts("PASS: OBD summary, support counts, multi-ECU timeouts, cancellation, 992 jobs and rediscovery");
}
