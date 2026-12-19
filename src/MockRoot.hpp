#pragma once
#include <cassert>
namespace model {
struct Area {
    float x1=0,y1=0,x2=1920,y2=1080;
    float GetWidth() const{return x2-x1;}
    float GetHeight() const{return y2-y1;}
};
// Stand-in for UTFWin's main window. An intermediate client can leave X and
// Y scales stale even after the client itself has returned to the screen size.
struct Root {
    Area area{};
    int updates=0;
    float clientW=1920,clientH=1080;
    float sx=1,sy=1;
    const Area& GetArea() const{return area;}
    void cachedFor(float w,float h){sx=area.GetWidth()/w;sy=area.GetHeight()/h;}
    void SetArea(const Area& a){
        assert(&a!=&area);
        assert(a.x1==area.x1 && a.y1==area.y1 && a.x2==area.x2 && a.y2==area.y2);
        ++updates;area=a;cachedFor(clientW,clientH);
    }
    bool help(float x,float y)const {
        return x*sx>=823 && x*sx<1097 && y*sy>=470 && y*sy<499;
    }
};
}
