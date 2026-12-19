#include "ClientFix.hpp"
#include "MockRoot.hpp"
#include <cstdio>
#include <initializer_list>
#include <limits>
using namespace clickfix;

int main(){
    Mode m{true,true,true,true,1920,1080,{0,0,1920,1080}};
    auto t=m;
    const RECT client=m.monitor;
    assert(permitted(m,client));
    t.canvasFullscreen=false;assert(!permitted(t,client));
    t=m;t.exclusive=false;assert(!permitted(t,client));
    t=m;t.active=false;assert(!permitted(t,client));
    t=m;t.deviceReady=false;assert(!permitted(t,client));
    t=m;t.width=1280;assert(!permitted(t,client));
    t=m;t.height=0;assert(!permitted(t,client));
    assert(!permitted(m,{-8,31,1912,1111}));
    t=m;t.monitor={-1920,100,0,1180};assert(permitted(t,t.monitor));

    model::Root root;Extent ui;
    assert(!recalc<model::Root>(nullptr,ui));
    for(auto invalid:{0.f,-1.f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}){
        root.area.x2=invalid;assert(!recalc(&root,ui)&&!root.updates);
        root.area.x2=1920;root.area.y2=invalid;assert(!recalc(&root,ui)&&!root.updates);
        root.area.y2=1080;
    }
    // A synthetic stale pair matching the direction in the report. The live
    // window now matches the monitor, so the 1.0 check alone misses this.
    root.cachedFor(1936,1041);
    assert(permitted(m,client)&&root.help(1098,466));
    std::printf("Model before at (1098,466) -> (%.2f,%.2f), help highlighted\n",1098*root.sx,466*root.sy);
    assert(recalc(&root,ui)&&root.updates==1);
    assert(ui.w==1920&&ui.h==1080&&!root.help(1098,466));
    assert(root.help(1096,470)&&root.help(823,498)&&!root.help(1097,470)&&!root.help(823,499));
    std::printf("Model after  at (1098,466) -> (%.2f,%.2f), help outside\n",1098*root.sx,466*root.sy);
    int cases=0,points=0;
    for(float width:{1280.f,1920.f,2560.f,3840.f})for(float height:{720.f,1080.f,1440.f,2160.f})
    for(float uiScale:{0.5f,1.f,1.25f,2.f})for(float dw:{-32.f,-8.f,0.f,16.f,44.f})
    for(float dh:{-39.f,-8.f,0.f,16.f,42.f}){
        root.clientW=width;root.clientH=height;
        root.area={2,3,2+width*uiScale,3+height*uiScale};
        root.cachedFor(width+dw,height+dh);assert(recalc(&root,ui));
        assert(root.sx==uiScale&&root.sy==uiScale&&root.clientW==width&&root.clientH==height);
        assert(root.area.x1==2 && root.area.y1==3);
        for(float x:{0.f,1.f,0.5f*width,width-1})for(float y:{0.f,1.f,height*0.5f,height-1}){
            assert(x*root.sx==x*uiScale && y*root.sy==y*uiScale);++points;
        }
        ++cases;
    }
    Sizes sizes;
    sizes.stable(m);sizes.observed(0,0);sizes.observed(1936,1041);sizes.observed(1920,1080);
    assert(sizes.interimW==1936 && sizes.interimH==1041);
    sizes.clear();assert(sizes.interimW==0&&sizes.lastW==1920);
    Cycle c;
    c.focus(10);assert(!c.due(120)&&c.due(150));
    c.checked(150);assert(!c.due(180)&&c.due(550));
    c.blur();assert(!c.due(20000));c.focus(20100);assert(!c.due(20101));
    c.focus(20170);assert(c.due(20240));c.waitForDevice(20240);assert(!c.due(20245)&&c.due(20440));
    c.checked(20440);c.checked(20900);c.checked(22200);assert(!c.due(99999));
    c.request(100000);assert(c.due(100000));c.blur();assert(!c.due(111111));
    c.focus(111111);c.waitForDevice(118999);assert(!c.due(120000));
    std::printf("PASS: %d scale combinations, %d points, guards, retries, focus.\n",cases,points);
}
