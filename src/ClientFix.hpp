#pragma once
#include <windows.h>
#include <cstdint>

namespace clickfix {
using Time=std::uint64_t;
struct Mode {
    bool canvasFullscreen, exclusive, active, deviceReady;
    UINT width,height;
    RECT monitor;
};
inline bool same(const RECT& a,const RECT& b) {
    return a.left==b.left && a.top==b.top && a.right==b.right && a.bottom==b.bottom;
}
inline bool permitted(const Mode& m,const RECT& client) {
    return m.canvasFullscreen && m.exclusive && m.active && m.deviceReady &&
        m.width>=320 && m.height>=200 && m.width<=32768 && m.height<=32768 &&
        m.monitor.right-m.monitor.left==static_cast<LONG>(m.width) &&
        m.monitor.bottom-m.monitor.top==static_cast<LONG>(m.height) && same(m.monitor,client);
}
struct Extent {
    float w=0,h=0;
    bool valid()const{return w>=1 && h>=1 && w<=65536 && h<=65536;}
};
// The UTFWin main window overrides SetArea and recalculates both input
// multipliers even if the rectangle is identical. Copy it before calling.
// Never set the UI to the pixel size of a display: its units can differ.
template<class Root>
bool recalc(Root* root,Extent& ui) {
    if(!root)return false;
    const auto area=root->GetArea();
    ui={area.GetWidth(),area.GetHeight()};
    if(!ui.valid())return false;
    root->SetArea(area);
    const auto& current=root->GetArea();
    return current.x1==area.x1 && current.y1==area.y1 &&
           current.x2==area.x2 && current.y2==area.y2;
}
// Collect dimensions only. A transient frame size is a clue, not proof
// of the previous mouse scale. Never infer a pixel offset from it.
struct Sizes {
    UINT lastW=0,lastH=0,interimW=0,interimH=0;
    void observed(UINT w,UINT h) {
        if(w && h && lastW && (w!=lastW||h!=lastH)){interimW=w;interimH=h;}
    }
    void stable(const Mode& m) {
        lastW=m.width;lastH=m.height;
        if(lastW==interimW&&lastH==interimH)clear();
    }
    void clear(){interimW=0;interimH=0;}
};
// Three bounded passes for late D3D9 resets. A focus loss cancels
// immediately, even when the game stops delivering update frames.
struct Cycle {
    bool active=false,pending=false;
    Time next=0,deadline=0;
    int samples=0;
    void start(Time now,int delay) {
        active=pending=true;
        samples=0;next=now+delay;deadline=now+5500;
    }
    void focus(Time now){if(!active)start(now,120);}
    void request(Time now){start(now,0);}
    void blur(){active=false;pending=false;}
    bool due(Time now)const{return active&&pending&&now>=next;}
    void waitForDevice(Time now){
        if(now>=deadline)pending=false;
        else next=now+120;
    }
    void checked(Time now){
        if(++samples>=3||now>=deadline)pending=false;
        else next=now+(samples==1?350:1000);
    }
};
}
