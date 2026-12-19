// SporeExclusiveClickFix 2.0, Win32. Spore ModAPI SDK 2.5.588.
// Work is confined to the game's canvas on its own UI thread.
#include "ClientFix.hpp"
#include <commctrl.h>
#include <d3d9.h>
#ifdef CLICKFIX_TEST
#include "TestHost.hpp"
#else
#include <Spore\ModAPI.h>
#include <Spore\App\Canvas.h>
#include <Spore\App\IMessageManager.h>
#include <Spore\App\ICheatManager.h>
#include <Spore\Graphics\RenderUtils.h>
#include <Spore\Graphics\IRenderer.h>
#include <Spore\UTFWin\IWindowManager.h>
#endif

namespace clickfix {
static UpdateMessageListenerPtr updateListener;
static HWND watched=nullptr;
static bool watching=false,manual=false,busy=false;
static Cycle cycle;
static Sizes sizes;
static bool resized=false;
static Time previous=0;
static constexpr UINT_PTR watchId=0x5E0F0001u;

static bool ours(HWND h) {
    DWORD pid=0;
    return h && GetWindowThreadProcessId(h,&pid)==GetCurrentThreadId() && pid==GetCurrentProcessId();
}
static bool active(HWND h) {
    return h==GetForegroundWindow() && ours(h) && (IsWindowVisible)(h) && !IsIconic(h);
}
static void resetFocus(){
    cycle.blur();
    manual=false;
    resized=false;
}
// A paused game may not issue any updates while away. Observe loss of focus
// on the Spore canvas itself and forward all messages intact. Never do
// graphics work from a window callback or read/alter mouse messages.
static LRESULT CALLBACK observe(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR) {
    if(h==watched && (msg==WM_KILLFOCUS || (msg==WM_ACTIVATEAPP && !wp) ||
       (msg==WM_ACTIVATE && LOWORD(wp)==WA_INACTIVE) || (msg==WM_SIZE && wp==SIZE_MINIMIZED))){
        resetFocus();
    }
    if(h==watched && msg==WM_SIZE && wp!=SIZE_MINIMIZED){
        sizes.observed(LOWORD(lp),HIWORD(lp));
        resized=true;
    }
    if(msg==WM_NCDESTROY){
        RemoveWindowSubclass(h,observe,id);
        if(h==watched){watched=nullptr;watching=false;resetFocus();}
    }
    return DefSubclassProc(h,msg,wp,lp);
}
static void bind(HWND h){
    if(watched==h)return;
    if(watched && watching && ours(watched))RemoveWindowSubclass(watched,observe,watchId);
    cycle=Cycle{};sizes=Sizes{};manual=resized=false;watched=h;
    watching=h && ours(h) && SetWindowSubclass(h,observe,watchId,0)!=FALSE;
}
static Mode modeFor(App::Canvas* canvas,HWND h){
    Mode m{};
    m.active=active(h);
    if(!m.active||!canvas||canvas->GetWindow()!=h)return m;
    m.canvasFullscreen=canvas->IsFullscreen();
    if(!m.canvasFullscreen)return m;
    auto* device=Graphics::RenderUtils::GetDevice();
    if(!device || device->TestCooperativeLevel()!=D3D_OK)return m;
    IDirect3DSwapChain9* chain=nullptr;
    if(FAILED(device->GetSwapChain(0,&chain))||!chain)return m;
    D3DPRESENT_PARAMETERS pp{};
    const HRESULT result=chain->GetPresentParameters(&pp);
    chain->Release(); // Do not retain any D3D objects across a device reset.
    if(FAILED(result)||(pp.hDeviceWindow&&pp.hDeviceWindow!=h))return m;
    MONITORINFO info{};
    info.cbSize=sizeof(info);
    auto monitor=MonitorFromWindow(h,MONITOR_DEFAULTTONULL);
    if(!monitor||!GetMonitorInfoW(monitor,&info))return m;
    m.deviceReady=true;
    m.exclusive=(pp.Windowed==FALSE);
    m.monitor=info.rcMonitor;
    m.width=pp.BackBufferWidth;m.height=pp.BackBufferHeight;
    return m;
}
// Diagnostic snapshots are only taken on an explicit fixmouse request.
// Compare the game canvas and renderer with Windows in a 1:1 client.
// No click, key, absolute position or pointer trajectory is written to disk.
// Rendering may lag a moving pointer. These deltas never drive corrections.
static void probe(App::Canvas* c,const Mode& m,const Extent& ui,const char* when) {
    auto* renderer=Graphics::IRenderer::Get();
    POINT first{},last{};
    if(!renderer||ui.w!=float(m.width)||ui.h!=float(m.height)||!(GetCursorPos)(&first))return;
    const auto& s=renderer->GetScreenInfo();
    const int x=first.x-m.monitor.left,y=first.y-m.monitor.top;
    const int w=int(m.width),h=int(m.height);
    const auto inside=[&](int a,int b){return a>=0 && a<w && b>=0 && b<h;};
    if(s.width!=w||s.height!=h||!inside(x,y)||!inside(s.mouseX,s.mouseY)||
       !inside(c->mnLastMouseX,c->mnLastMouseY)||!(GetCursorPos)(&last)||
       last.x!=first.x||last.y!=first.y||!active(watched))return;
    ModAPI::Log("ExclusiveClickFix %s delta canvas=%d,%d render=%d,%d",when,
        c->mnLastMouseX-x,c->mnLastMouseY-y,s.mouseX-x,s.mouseY-y);
}
static void retry(Time now,const Mode& m,const RECT& client,const char* stage) {
    cycle.waitForDevice(now);
    if(cycle.pending)return;
    ModAPI::Log("ExclusiveClickFix skipped %s full=%d ready=%d dx=%ux%u client=%ld,%ld %ldx%ld",
      stage,int(m.exclusive),int(m.deviceReady),m.width,m.height,client.left-m.monitor.left,
      client.top-m.monitor.top,client.right-client.left,client.bottom-client.top);
    if(manual)App::ConsolePrintF(u8"Пересчёт пропущен.");
    manual=false;sizes.clear();
}
static void sample(App::Canvas* canvas,HWND h,Time now) {
    const Mode m=modeFor(canvas,h);
    RECT client{};
    // Use the very same client area the UI uses as the divisor.
    if(m.deviceReady)canvas->GetClientArea(client);
    if(!permitted(m,client)||canvas->mbInMovingSizeLoop||canvas->mbInSizingLoop||
       canvas->mbInMovingLoop){retry(now,m,client,"mode");return;}
    auto* wm=UTFWin::IWindowManager::Get();
    auto* root=wm?wm->GetMainWindow():nullptr;
    if(!root){retry(now,m,client,"ui");return;}
    const bool first=cycle.samples==0;
    if(first && manual){
        const auto area=root->GetArea();
        probe(canvas,m,{area.GetWidth(),area.GetHeight()},"before");
    }
    Extent ui{};
    if(!cycle.active||h!=watched||!active(h)||!canvas->IsFullscreen()){resetFocus();return;}
    if(!recalc(root,ui)){retry(now,m,client,"area");return;}
    if(!cycle.active||h!=watched)return;
    sizes.stable(m);
    cycle.checked(now);
    if(first){
        ModAPI::Log("ExclusiveClickFix %s scale reset client=%ux%u ui=%dx%d transient=%ux%u",
            manual?"manual":"auto",m.width,m.height,int(ui.w),int(ui.h),sizes.interimW,sizes.interimH);
        if(manual)App::ConsolePrintF(u8"Масштаб мыши пересчитан.");
    }
    if(!cycle.pending){
        if(manual)probe(canvas,m,ui,"after");
        manual=false;sizes.clear();
    }
}
static void frame(){
    if(busy)return;
    const Time now=GetTickCount64();
    const Time gap=now-previous;previous=now;
    auto* canvas=App::Canvas::Get();
    HWND h=canvas?canvas->GetWindow():nullptr;
    if(!h||!ours(h)){bind(nullptr);return;}
    bind(h);
    if(!active(h)||!canvas->IsFullscreen()){resetFocus();return;}
    if(resized||(!watching && cycle.active && !cycle.pending && gap>400)){
        if(!manual)cycle.start(now,120);
        resized=false;
    }
    cycle.focus(now);
    if(!cycle.due(now))return;
    busy=true;
    sample(canvas,h,now);
    busy=false;
}
class FixMouse final:public ArgScript::ICommand{
public:
    const char* GetDescription(ArgScript::DescriptionMode) const override{
        return u8"fixmouse — пересчитать масштаб мыши на полном экране.";
    }
    void ParseLine(const ArgScript::Line&) override{
        auto* c=App::Canvas::Get();
        if(!c||!c->IsFullscreen()||!active(c->GetWindow())){
            App::ConsolePrintF(u8"Нужен полный экран.");
            return;
        }
        bind(c->GetWindow());
        cycle.request(GetTickCount64());manual=true;
    }
};
static void init(){
    updateListener=App::AddUpdateFunction([](){frame();});
    auto* cheats=App::ICheatManager::Get();
    if(cheats&&!cheats->GetCheat("fixmouse"))cheats->AddCheat("fixmouse",new FixMouse());
    if(cheats)ModAPI::Log("ExclusiveClickFix 2.0 loaded (native D3D9 fullscreen only)");
}
static void dispose(){
    bind(nullptr);
    if(updateListener&&App::IMessageManager::Get())App::RemoveUpdateFunction(updateListener);
    updateListener=nullptr;
}
}
BOOL APIENTRY DllMain(HMODULE,DWORD why,LPVOID){
    if(why==DLL_PROCESS_ATTACH){
        ModAPI::AddPostInitFunction(clickfix::init);
        ModAPI::AddDisposeFunction(clickfix::dispose);
    }
    return TRUE;
}
