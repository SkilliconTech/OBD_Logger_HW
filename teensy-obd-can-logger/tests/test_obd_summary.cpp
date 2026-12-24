#include "../TeensyOBDSDLogger/ObdRequestSummary.h"
#include <cassert>
#include <cstdio>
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
  s.event("POSITIVE");s.event("NO_RESPONSE_TIMEOUT");
  s.submitted(cfg,0);s.event("RESPONSE_PENDING");s.event("POSITIVE");s.event("NEGATIVE");s.event("REQUEST_END");
  s.submitted(cfg,0);s.event("NO_RESPONSE_TIMEOUT");s.event("EXPECTED_RESPONSE_MISSING");s.event("EXPECTED_RESPONSE_MISSING");s.event("REQUEST_END");
  s.submitted(cfg,2);s.event("POSITIVE");s.event("ISOTP_TIMEOUT");s.event("RESPONSE_DEADLINE");s.event("REQUEST_END");
  s.submitted(cfg,3);s.event("CANCELLED");s.event("NEGATIVE");
  assert(s.unique==3&&s.total==4&&s.positive==2&&s.negative==1&&s.timeouts==2&&s.missing==2&&s.cancelled==1);
  assert(s.format(out,sizeof out,cfg)&&strstr(out,"Skipped requests : 1")&&strstr(out,"Total requests submitted : 4"));
  assert(!s.format(out,8,cfg));
  s=ObdRequestSummary();cfg.count=992;
  for(unsigned i=0;i<992;++i){s.submitted(cfg,i);s.event("REQUEST_END");}
  assert(s.unique==992&&s.total==992);
  s=ObdRequestSummary();cfg.automaticRequests=true;cfg.count=1;
  cfg.jobs[0].bytes[0]=9;cfg.jobs[0].bytes[1]=255;
  s.submitted(cfg,0);s.event("REQUEST_END");
  cfg.count=2;cfg.jobs[1]=cfg.jobs[0];cfg.jobs[0].bytes[0]=6;
  s.snapshot(cfg,scan);s.submitted(cfg,1);s.event("REQUEST_END");s.submitted(cfg,0);
  assert(s.unique==2&&s.total==3&&s.format(out,sizeof out,cfg)&&strstr(out,"Generated requests : 2"));
  puts("PASS: OBD summary, support counts, multi-ECU timeouts, cancellation, 992 jobs and rediscovery");
}
