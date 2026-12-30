// Standalone Windows tests. Only enumeration is simulated. The pipe exercises
// the actual asynchronous read, pending I/O, loss, re-scan and close paths.
#include <windows.h>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>
#include "controller.hpp"
namespace {
wchar_t endpoint[120]{};
int scans = 0;
UINT listPads(RAWINPUTDEVICELIST* list, UINT* count, UINT) {
    if (!list) { ++scans; *count = 1; return 0; }
    list[0] = {reinterpret_cast<HANDLE>(123), RIM_TYPEHID};
    return 1;
}
UINT getInfo(HANDLE, UINT query, LPVOID data, UINT* count) {
    if (query == RIDI_DEVICEINFO) {
        auto& info = *static_cast<RID_DEVICE_INFO*>(data);
        info.dwType = RIM_TYPEHID;
        info.hid = {0x054c, 0x0ce6, 0, 1, 5};
        return sizeof info;
    }
    assert(query == RIDI_DEVICENAME);
    if (!data) { *count = static_cast<UINT>(wcslen(endpoint)+1); return 0; }
    wcscpy_s(static_cast<wchar_t*>(data),*count,endpoint);
    return *count;
}
}
#define GetRawInputDeviceList listPads
#define GetRawInputDeviceInfoW getInfo
#include "controller_hid.hpp"
#undef GetRawInputDeviceList
#undef GetRawInputDeviceInfoW

namespace {
using namespace manette;
using Report = std::array<uint8_t,78>;
void reports() {
    assert(model(0x54c,0x0ce6)==Sony::dualSense && model(0x54c,0x0df2)==Sony::dualSense);
    for (auto pid : {0x05c4,0x09cc,0x0ba0}) assert(model(0x54c,pid)==Sony::dualShock4);
    assert(model(1,0x0ce6)==Sony::none && model(0x54c,0)==Sony::none);
    struct Format { Sony type; uint8_t id; DWORD length; size_t axes, keys, triggers; };
    for (const Format f : {Format{Sony::dualSense,1,64,1,8,5}, {Sony::dualSense,0x31,78,2,9,6},
             {Sony::dualSense,1,10,1,5,8}, {Sony::dualShock4,1,64,1,5,8},
             {Sony::dualShock4,0x11,78,3,7,10}}) {
        Report bytes{};
        bytes[0]=f.id;
        for(int i=0;i<4;i++)bytes[f.axes+i]=128;
        bytes[f.axes+2]=255;
        bytes[f.triggers]=40;
        bytes[f.triggers+1]=200;
        bytes[f.keys+1]=1;
        Raw r{};
        for(int d=0;d<=8;d++) {
            bytes[f.keys]=static_cast<uint8_t>(d|0x20);
            const auto before=bytes;
            assert(decode(f.type,bytes.data(),f.length,r) && bytes==before);
            constexpr WORD expected[]={1,9,8,10,2,6,4,5,0};
            assert(r.buttons==(0x1100|expected[d]) && r.lt==40 && r.rt==200 && r.rx==32639 && r.ry==0);
        }
        bytes[f.keys]=2; bytes[f.triggers+1]=0;
        assert(decode(f.type,bytes.data(),f.length,r));
        Pad flow;
        flow.read(&r);
        assert(flow.held==0x820 && flow.down(LB) && flow.down(Right) && !flow.down(Left));
        bytes[f.keys]=6;
        assert(decode(f.type,bytes.data(),f.length,r));
        flow.read(&r);
        assert(flow.down(Left) && !flow.down(Right));
        bytes[f.keys]=0xf8; bytes[f.keys+1]=0xf3;
        assert(decode(f.type,bytes.data(),f.length,r) && r.buttons==0xf3f0);
        assert(!decode(f.type,bytes.data(),9,r) && !r.buttons);
        bytes[0]=0x70;
        assert(!decode(f.type,bytes.data(),f.length,r));
    }
    Raw r{};
    Report bad{0x31};
    assert(!decode(Sony::dualSense,bad.data(),77,r));
    assert(!decode(Sony::dualShock4,bad.data(),78,r));
    assert(!decode(Sony::none,bad.data(),78,r));
    assert(code("L1")==LB && code("DpadRight")==Right && code("Rond")==B);
}

// Real USB reads can group two 64-byte reports. Alternate lengths as on a
// connected DualSense and verify that L1 stays held until the last release.
void usbBatches() {
    std::array<uint8_t,128> pair{};
    for (unsigned off : {0u,64u}) {
        pair[off]=1;
        for(int i=1;i<=4;++i) pair[off+i]=128;
        pair[off+8]=8;
        pair[off+9]=1;
    }
    Raw r{};
    Pad pad{};
    for (int i=0;i<120;++i) {
        const auto initial=pair;
        assert(decode(Sony::dualSense,pair.data(),(i%3)==1 ? 128 : 64,r));
        assert(initial==pair);
        pad.read(&r);
        assert(pad.down(LB) && pad.moved==(i==0) && r.buttons==0x100);
    }
    pair[8]=6; pair[64+8]=2;
    pair[64+3]=255; pair[64+6]=200;
    assert(decode(Sony::dualSense,pair.data(),128,r));
    assert(r.buttons==0x108 && r.rx==32639 && r.rt==200);
    pair[64+9]=0; pair[64+8]=8; pair[6]=255; // R2 in the first report is not L1
    assert(decode(Sony::dualSense,pair.data(),128,r) && !r.buttons);
    pair[64+5]=6; pair[64+6]=1;
    assert(decode(Sony::dualShock4,pair.data(),128,r) && r.buttons==0x104);
    pair[64]=0;
    assert(!decode(Sony::dualSense,pair.data(),128,r) && !r.buttons);
}

struct MockSony {
    Raw* sample=nullptr;
    int calls=0;
    void poll(Samples& input, ULONGLONG) { ++calls; input[1]=sample; }
};
Raw host{};
int hostCalls=0;
void selection() {
    ControllerInput<MockSony> input;
    Raw sony{};
    input.readHost=+[](Raw* r)->BOOL{++hostCalls;*r=host;return TRUE;};
    input.enabled=false;
    input.poll(false);
    assert(!input.state.pad.there && !hostCalls && !input.sony.calls);
    input.enabled=true;
    input.sony.sample=&sony;
    auto& state=input.state;
    host.buttons=0x100;
    sony.rx=16000;
    input.poll(false);
    assert(state.pad.down(LB) && !state.playstation);
    sony={};sony.buttons=8;
    input.poll(true);
    assert(!state.pad.down(Right)); // two devices must not form one chord
    host.buttons=0;
    sony.buttons=0x100;
    input.poll(false);
    assert(state.pad.down(LB) && state.playstation);
    // Duplicate reports during a long press, then a second distinct press.
    int edges=0;
    for (auto keys : {0x108,0x108,0x108,0x100,0x104,0x104,0x100}) {
        sony.buttons=host.buttons=static_cast<WORD>(keys);
        input.poll(true);
        if (state.pad.moved && (state.pad.down(Left)||state.pad.down(Right)))++edges;
    }
    assert(edges==2 && state.source==1);
    input.sony.sample=nullptr;
    input.poll(true);
    assert(state.lost && !state.pad.there && !state.pad.held);
    input.kindHost=+[]{return 2;};
    input.poll(false);
    assert(!state.lost && state.source==0 && state.playstation);
    state.style=symbols("xbox"); input.poll(false); assert(!state.playstation);
    input.kindHost=nullptr;
    state.style=symbols("PS"); input.poll(false); assert(state.playstation);
    state.style=symbols("auto");
    input.readHost=nullptr; input.sony.sample=&sony;
    input.poll(false); assert(state.playstation && state.pad.down(LB));
    input.sony.sample=nullptr;input.poll(false);assert(!state.pad.there);
}
HANDLE pipeServer() {
    auto h=CreateNamedPipeW(endpoint,PIPE_ACCESS_OUTBOUND|FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_MESSAGE|PIPE_WAIT|PIPE_REJECT_REMOTE_CLIENTS,1,4096,4096,0,nullptr);
    assert(h!=INVALID_HANDLE_VALUE);
    return h;
}
void transport() {
    swprintf_s(endpoint,L"\\\\.\\pipe\\DevilFlippy-controller-test-%lu",GetCurrentProcessId());
    auto h=pipeServer();
    Samples s{};
    Report packet{1,128,128,128,128,0,0,0,2,1};
    auto send=[&]{
        DWORD n=0;
        assert(WriteFile(h,packet.data(),64,&n,nullptr) && n==64);
    };
    {
        SonyReader reader;
        reader.poll(s,100);
        assert(scans==1 && !s[1]);
        send();
        reader.poll(s,110);
        assert(s[1] && s[1]->buttons==0x108);
        reader.poll(s,111);
        assert(s[1] && s[1]->buttons==0x108);
        uint8_t both[128]{};
        memcpy(both,packet.data(),64);
        memcpy(both+64,packet.data(),64);
        both[64+8]=6;
        DWORD count=0;
        assert(WriteFile(h,both,128,&count,nullptr) && count==128);
        reader.poll(s,115);
        assert(s[1] && s[1]->buttons==0x104);
        packet[8]=8;packet[9]=0;
        send();
        reader.poll(s,120);
        assert(s[1] && s[1]->buttons==0);
        reader.poll(s,1120);
        assert(!s[1] && scans==1);
        assert(CloseHandle(h));
        reader.poll(s,1150);
        assert(!s[1]);
        h=pipeServer();
        reader.poll(s,3100);
        assert(scans==2);
        packet[8]=6;packet[9]=1;send();
        reader.poll(s,3110);
        assert(s[1] && s[1]->buttons==0x104);
    } // pending read is cancelled
    assert(CloseHandle(h));
}
}
int main() {
    _set_error_mode(_OUT_TO_STDERR);
    reports();
    usbBatches();
    selection();
    transport();
    std::puts("Controller OK: 5 HID formats, batched USB, routing, held inputs, async read, loss and reconnect");
}
