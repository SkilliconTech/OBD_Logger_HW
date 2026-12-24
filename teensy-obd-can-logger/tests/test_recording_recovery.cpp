#include "../TeensyOBDSDLogger/RecordingRecovery.h"
#include "../TeensyOBDSDLogger/StoragePaths.h"
#include <assert.h>
#include <stdio.h>
#include <initializer_list>
using namespace recovery;

int main(){
  for(bool passive : {false,true}){
    Session a,b,c,d;
    a.index=17;a.passive=passive;a.fingerprint=0xaabbccddu;
    auto r=a.encode();
    assert(a.verified(r));
    assert(!a.verified(Record{}));
    Record stale=r;
    ++stale.packed;stale.check=Session::checksum(stale);
    assert(!a.verified(stale)); // valid checksum for a different file
    for(unsigned bit=0;bit<32;++bit){
      Record bad=r;bad.check^=1u<<bit;assert(!a.verified(bad));
      bad=r;bad.latest^=1u<<bit;assert(!a.verified(bad));
      bad=r;bad.packed^=1u<<bit;assert(!a.verified(bad));
      bad=r;bad.fingerprint^=1u<<bit;assert(!a.verified(bad));
    }
    assert(b.boot(false,r,100)==Action::Menu);
    assert(b.boot(true,Record{},100)==Action::Menu);
    for(unsigned i=0;i<32;++i){
      Record damaged=r;damaged.fingerprint^=1u<<i;
      assert(b.boot(true,damaged,100)==Action::Invalid);
    }
    assert(b.boot(true,r,100)==Action::Resume);
    assert(b.matches(passive,a.fingerprint)&&b.index==17&&b.count==1);
    assert(!b.matches(!passive,a.fingerprint)&&!b.matches(passive,1));
    char path[48];
    assert(automatic::formatLogPath(path,sizeof path,b.index+1,"SkiDrive_1757338",passive));
    assert(!strcmp(path,passive?"/CAN_LOG/18_CAN_1757338.ASC":"/OBD_LOG/18_OBD_1757338.LOG"));
    b.index=18;
    assert(c.boot(true,b.encode(),230)==Action::Resume&&c.count==2&&c.index==18);
    assert(d.boot(true,c.encode(),400)==Action::Blocked);
    assert(d.boot(true,c.encode(),401)==Action::Resume&&d.count==2);
    assert(a.boot(true,d.encode(),530)==Action::Blocked);
    assert(a.boot(true,d.encode(),702)==Action::Resume&&a.count==1);
    assert(c.boot(true,b.encode(),99)==Action::Invalid);
    assert(d.boot(true,b.encode(),401)==Action::Resume&&d.count==1);
    assert(c.boot(true,b.encode(),100)==Action::Resume&&c.count==2);
    assert(d.boot(true,c.encode(),100)==Action::Blocked);
    r.check=0;
    assert(d.boot(true,r,300)==Action::Menu);
  }
  puts("Recording recovery policy tests passed");
}
