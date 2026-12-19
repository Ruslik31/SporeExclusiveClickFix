#define CLICKFIX_TEST
#include "SporeExclusiveClickFix.cpp"
static void advance(int ms) {
    test::timeMs+=ms;
    test::update();
    assert(test::refs==0);
}
int main(){
    using namespace test;
    h=CreateWindowExW(0,L"STATIC",L"ClickFix integration test (invisible)",WS_POPUP|WS_SYSMENU,
        10,10,1024,768,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    assert(h&&!::IsWindowVisible(h));
    const auto flags=GetWindowLongW(h,GWL_STYLE);
    RECT before{},after{};
    assert(GetWindowRect(h,&before));
    MONITORINFO mi{};mi.cbSize=sizeof(mi);
    assert(GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTOPRIMARY),&mi));
    client=mi.rcMonitor;
    const int w=client.right-client.left,d=client.bottom-client.top;
    params.hDeviceWindow=h;params.BackBufferWidth=w;params.BackBufferHeight=d;
    root.clientW=root.area.x2=float(w);root.clientH=root.area.y2=float(d);
    const auto stale=[&](){root.cachedFor(float(w+16),float(d-39));};
    const auto normal=[&](){return root.sx==1 && root.sy==1;};
    const auto back=[&](){
        SendMessageW(h,WM_ACTIVATEAPP,FALSE,0);
        assert(!clickfix::cycle.active);
        SendMessageW(h,WM_ACTIVATEAPP,TRUE,0);
        advance(10);
    };
    auto* c=App::Canvas::Get();
    stale();
    assert(DllMain(nullptr,DLL_PROCESS_ATTACH,nullptr));
    startup();advance(1);advance(200);assert(!normal()&&clickfix::watching);
    auto* cmd=App::ICheatManager::Get()->GetCheat("fixmouse");
    assert(cmd);
    cmd->ParseLine({});advance(5);assert(!normal()&&!root.updates);
    c->fullscreen=true;
    params.Windowed=TRUE;advance(10);advance(250);advance(6000);assert(!normal()&&!root.updates);
    params.Windowed=FALSE;ready=false;
    back();advance(200);assert(!normal());ready=true;
    advance(160);assert(normal()&&root.updates==1);
    stale();advance(380);assert(normal());stale();advance(1100);assert(normal());
    assert(!clickfix::cycle.pending && root.updates==3);
    auto old=reads;
    for(int i=0;i<200;++i)advance(16);
    assert(reads==old && !probes); // no per-frame D3D reads or cursor polling
    stale();back();advance(100);assert(!normal());advance(40);assert(normal());
    stale();advance(390);assert(normal());
    stale();foreground=false;advance(400);assert(!normal());
    foreground=true;advance(100);advance(150);assert(normal());
    stale();back();managerPresent=false;advance(150);assert(!normal());
    managerPresent=true;rootPresent=false;advance(150);assert(!normal());
    rootPresent=true;c->mbInMovingSizeLoop=true;advance(150);assert(!normal());
    c->mbInMovingSizeLoop=false;client.left-=8;advance(160);assert(!normal());
    client=mi.rcMonitor;advance(160);assert(normal());
    params.BackBufferWidth=w-1;stale();back();advance(180);advance(6000);assert(!normal());
    params.BackBufferWidth=w;paramsOk=false;
    back();advance(200);assert(!normal()&&!refs);
    paramsOk=true;params.hDeviceWindow=HWND_MESSAGE;advance(500);assert(!normal());
    params.hDeviceWindow=h;advance(170);assert(normal());
    advance(500);advance(1200);
    assert(!probes);
    // Standalone delayed WM_SIZE also re-arms a bounded cycle without moving the window.
    SendMessageW(h,WM_SIZE,SIZE_RESTORED,MAKELPARAM(w+16,d-39));
    SendMessageW(h,WM_SIZE,SIZE_RESTORED,MAKELPARAM(w,d));
    assert(clickfix::sizes.interimW==UINT(w+16));
    stale();advance(1);advance(150);assert(normal());
    advance(500);advance(1100);assert(!clickfix::cycle.pending);
    c->mnLastMouseX=w/2;c->mnLastMouseY=d/2;
    fakePointer={client.left+w/2,client.top+d/2};
    auto& screen=Graphics::IRenderer::Get()->info;
    screen={w,d,w/2-9,d/2+17};
    stale();cmd->ParseLine({});advance(1);assert(normal());
    assert(test::log.find("manual scale reset")!=std::string::npos);
    assert(test::log.find("before delta canvas=0,0 render=-9,17")!=std::string::npos);
    screen={w,d,w/2,d/2};
    advance(370);advance(1100);
    assert(test::log.find("after delta canvas=0,0 render=0,0")!=std::string::npos && probes==4);
    assert(test::console.find(u8"Масштаб мыши пересчитан.")!=std::string::npos);
    stale();cmd->ParseLine({});foreground=false;advance(10);assert(!normal()&&!clickfix::manual);
    assert(GetWindowRect(h,&after)&&clickfix::same(before,after));
    assert(GetWindowLongW(h,GWL_STYLE)==flags&&!::IsWindowVisible(h));
    cleanup();assert(!test::update && !clickfix::watched);
    DWORD_PTR userData=0;
    assert(!GetWindowSubclass(h,clickfix::observe,clickfix::watchId,&userData));
    assert(DestroyWindow(h));
    std::printf("PASS: focus without frames, late reset, WM_SIZE, D3D and UI guards, fixmouse, cleanup. %d mock D3D reads, %d UI recalculations, unchanged hidden Win32 window.\n",reads,root.updates);
}
