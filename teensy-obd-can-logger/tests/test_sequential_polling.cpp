#include "../TeensyOBDSDLogger/DiagnosticCore.h"
#include "../TeensyOBDSDLogger/Discovery.h"
#include "../TeensyOBDSDLogger/Schedule.h"
#include <cassert>
#include <vector>
#include <string>
#include <initializer_list>
#include <cstdio>
struct Fake:obd::Sink{
  std::vector<std::string> events;
  bool send(const obd::Frame&)override{return true;}
  void event(const char *kind,uint32_t,const uint8_t*,size_t)override{events.push_back(kind);}
  bool saw(const char *kind){for(const auto &e:events)if(e==kind)return true;return false;}
};
obd::Frame frame(uint32_t id,std::initializer_list<uint8_t> data){
  obd::Frame f={};f.id=id;f.len=uint8_t(data.size());unsigned i=0;for(auto b:data)f.data[i++]=b;return f;
}
int main(){
  static Fake sink;static obd::DiagnosticCore core(sink);obd::Address address;
  core.setResponseWindow(70);core.setFixedInitialWindow(true);
  uint32_t ids[]={0x7e8,0x7e9};const uint8_t rpm[]={1,12};
  {
    struct DelayedMailbox:Fake{
      bool sendRequest(const obd::Frame &f,uint32_t &stamp)override{
        stamp+=900u; // Request preparation must not consume the response window.
        return send(f);
      }
    };
    static DelayedMailbox bus;
    static obd::DiagnosticCore precise(bus);
    precise.setResponseWindow(70);precise.setFixedInitialWindow(true);
    const auto reply=frame(ids[0],{4,0x41,12,0,0});
    for(uint32_t start:{100000u,0xfffff000u}){
      const uint32_t submitted=start+900u;
      for(uint32_t delay:{69030u,69200u,69540u,69970u,69999u,70000u,70001u}){
        bus.events.clear();
        assert(precise.startUs(rpm,2,address,start,ids,1));
        precise.receiveUs(reply,submitted-1);
        assert(!bus.saw("POSITIVE"));
        precise.tickUs(submitted+69000u);
        assert(precise.busy());
        // Drain by capture time, then check the timeout at a later loop time.
        precise.receiveUs(reply,submitted+delay);
        precise.tickUs(submitted+81000u);
        assert(!precise.busy());
        assert(bus.saw("POSITIVE")== (delay<70000u));
        assert(bus.saw("LATE_INITIAL_RESPONSE")== (delay>=70000u));
        assert(bus.saw("EXPECTED_RESPONSE_MISSING")== (delay>=70000u));
      }
      bus.events.clear();
      assert(precise.startUs(rpm,2,address,start,ids,2));
      precise.receiveUs(reply,submitted+5000u);
      precise.tickUs(submitted+69999u);assert(precise.busy());
      precise.tickUs(submitted+70000u);
      assert(!precise.busy()&&bus.saw("EXPECTED_RESPONSE_MISSING"));
    }
    puts("PASS: submission clock, four near-deadline delays, 69999/70000/70001 us, delayed drain and rollover");
  }
  assert(core.start(rpm,2,address,0,ids,1));
  core.receive(frame(ids[0],{4,0x41,12,0,0}),6);core.tick(6);assert(!core.busy());
  assert(core.start(rpm,2,address,6,ids,1)); // No forced 10 ms gap.
  core.receive(frame(ids[0],{4,0x41,12,0,0}),21);core.tick(21);assert(!core.busy());
  assert(core.start(rpm,2,address,100,ids,2));
  core.receive(frame(ids[0],{4,0x41,12,0,0}),106);core.tick(106);assert(core.busy());
  core.receive(frame(ids[1],{4,0x41,12,0,0}),115);core.tick(115);assert(!core.busy());
  assert(core.start(rpm,2,address,115,ids,1));core.tick(184);assert(core.busy());
  core.tick(185);assert(!core.busy()&&sink.saw("NO_RESPONSE_TIMEOUT"));
  assert(core.start(rpm,2,address,200,ids,2));
  core.receive(frame(ids[0],{4,0x41,12,0,0}),206);
  core.tick(269);assert(core.busy());core.tick(270);assert(!core.busy()); // Not 276.
  sink.events.clear();assert(core.start(rpm,2,address,300,ids,1));
  core.receive(frame(ids[0],{4,0x41,12,0,0}),370); // Arrival after deadline, before tick.
  assert(sink.saw("LATE_INITIAL_RESPONSE")&&!sink.saw("POSITIVE"));core.tick(370);assert(!core.busy());
  for(uint8_t mode: {1,2,3,4,5,6,7,8,9,10}){
    sink.events.clear();
    const uint8_t req[]={mode,0,0};
    const size_t length=mode==2?3:(mode==3||mode==4||mode==7||mode==10?1:2);
    assert(core.start(req,length,address,400,ids,1));
    core.receive(frame(ids[0],{3,0x7f,mode,0x78}),406);
    core.tick(469);assert(core.busy());
    core.tick(470);
    const bool allowed=mode==4||mode==8||mode==9;
    assert(core.busy()==allowed);
    assert(sink.saw("RESPONSE_PENDING")==allowed);
    assert(sink.saw("UNEXPECTED_RESPONSE_PENDING")==!allowed);
    if(allowed)core.cancel();
  }
  sink.events.clear();
  assert(core.start(rpm,2,address,500,ids,1));
  core.receive(frame(ids[0],{3,0x7f,1,0x78}),506);
  core.receive(frame(ids[0],{4,0x41,12,0,0}),520);core.tick(520);
  assert(!core.busy()&&sink.saw("POSITIVE"));
  const uint8_t clear[]={4};
  assert(core.start(clear,1,address,600,ids,1));
  core.receive(frame(ids[0],{3,0x7f,4,0x78}),606);core.tick(670);assert(core.busy());
  core.receive(frame(ids[0],{1,0x44}),900);core.tick(900);assert(!core.busy());
  assert(core.start(clear,1,address,1000,ids,1));
  core.receive(frame(ids[0],{3,0x7f,4,0x78}),1006);
  core.tick(10999);assert(core.busy());core.tick(11000);assert(!core.busy());
  // Two 149 ms gaps are valid even though the whole VIN takes over 150 ms.
  sink.events.clear();
  const uint8_t vin[]={9,2};assert(core.start(vin,2,address,12000,ids,1));
  core.receive(frame(ids[0],{0x10,0x14,0x49,2,1,'1','H','G'}),12006);
  core.tick(12070);assert(core.busy());
  core.receive(frame(ids[0],{0x21,'C','M','8','2','6','3','3'}),12155);
  core.tick(12200);assert(core.busy());
  core.receive(frame(ids[0],{0x22,'A','0','0','4','3','5','2'}),12304);
  core.tick(12304);assert(!core.busy() && sink.saw("POSITIVE") && !sink.saw("ISOTP_TIMEOUT"));
  automatic::Discovery inventory;inventory.observe(ids[0]);inventory.observe(ids[1]);
  uint32_t expected[8];
  assert(inventory.expected(rpm,2,expected,true)==2); // Unknown maps retain both known ECUs.
  const uint8_t dtc[]={3};assert(inventory.expected(dtc,1,expected,true)==2);
  inventory.overflow=true;assert(inventory.expected(rpm,2,expected,true)==0);
  automatic::Job jobs[256];automatic::Schedule order;order.begin();
  for(unsigned i=0;i<768;++i)assert(order.select(jobs,256)==int(i%256));
  // Discovery keeps one base collection window, then uses advertised
  // continuation-map responders rather than waiting 70 ms unconditionally.
  uint8_t mapRequest[3];uint32_t discovered[8];
  const uint8_t baseMap[]={0x41,0,0,0,0,1};
  for(unsigned responders=1;responders<=3;responders+=2){
    automatic::Discovery scan;scan.begin();
    assert(scan.request(mapRequest)==2);
    assert(scan.expected(mapRequest,2,discovered,true)==0);
    for(unsigned i=0;i<responders;++i)assert(scan.receive(0x7e8+i,baseMap,sizeof baseMap));
    // A reply alone cannot close the base collection window early.
    assert(core.start(mapRequest,2,address,20000,nullptr,0));
    core.receive(frame(0x7e8,{6,0x41,0,0,0,0,1}),20006);
    core.tick(20006);assert(core.busy());core.tick(20070);assert(!core.busy());
    scan.finishTransaction();assert(scan.request(mapRequest)==2&&mapRequest[1]==0x20);
    size_t count=scan.expected(mapRequest,2,discovered,true);assert(count==responders);
    assert(core.start(mapRequest,2,address,20100,discovered,count));
    for(unsigned i=0;i<responders;++i){
      core.receive(frame(0x7e8+i,{6,0x41,0x20,0,0,0,0}),20106+i*4);
      core.tick(20106+i*4);assert(core.busy()==(i+1<responders));
    }
    assert(core.start(mapRequest,2,address,20200,discovered,count));
    if(responders>1)core.receive(frame(0x7e8,{6,0x41,0x20,0,0,0,0}),20206);
    core.tick(20269);assert(core.busy());core.tick(20270);assert(!core.busy());
    scan.overflow=true;assert(scan.expected(mapRequest,2,discovered,true)==0);
  }
  automatic::Discovery uncertain;uncertain.begin();
  assert(uncertain.receive(0x7e8,baseMap,sizeof baseMap));
  assert(uncertain.observe(0x7e9)); // No map from this known ECU.
  uncertain.finishTransaction();uncertain.finishTransaction();uncertain.request(mapRequest);
  assert(uncertain.expected(mapRequest,2,discovered,true)==0);
  uint8_t otherRequest[]={1,12};assert(uncertain.expected(otherRequest,2,discovered,true)==0);
  puts("PASS: 6/15 ms early completion, multi-ECU wait, exact 70 ms initial deadline, late arrival, long VIN/pending and 256-job sequence");
}
