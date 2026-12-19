#pragma once
// Only used for a standalone integration test. The test owns one hidden HWND.
// Activation and D3D status are driven locally, never by controlling the desktop.
#include "MockRoot.hpp"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
namespace test {
inline HWND h=nullptr;
inline RECT client{};
inline model::Root root;
inline bool managerPresent=true,rootPresent=true;
inline int probes=0;
inline POINT fakePointer{};
inline std::string console;
inline bool foreground=true;
inline ULONGLONG timeMs=3000;
inline std::string log;
inline void(*startup)()=nullptr;
inline void(*cleanup)()=nullptr;
inline void(*update)()=nullptr;
inline D3DPRESENT_PARAMETERS params{};
inline bool ready=true,paramsOk=true;
inline int refs=0,reads=0;
struct Chain {
    HRESULT GetPresentParameters(D3DPRESENT_PARAMETERS* out){
        ++reads;*out=params;return paramsOk?S_OK:E_FAIL;
    }
    void Release(){assert(refs==1);--refs;}
};
struct Device {
    Chain chain;
    HRESULT TestCooperativeLevel(){return ready?D3D_OK:D3DERR_DEVICELOST;}
    HRESULT GetSwapChain(UINT index,Chain** out){
        assert(!index&&!refs);*out=&chain;++refs;return S_OK;
    }
};
}
namespace clickfix {
// Only shadow the minimum APIs needed to run tests without ever taking focus.
using IDirect3DSwapChain9=test::Chain;
inline BOOL GetCursorPos(POINT* p){++test::probes;*p=test::fakePointer;return TRUE;}
inline HWND GetForegroundWindow(){return test::foreground?test::h:nullptr;}
inline BOOL IsWindowVisible(HWND h){return h==test::h;}
inline ULONGLONG GetTickCount64(){return test::timeMs;}
}
namespace ModAPI {
inline void AddPostInitFunction(void(*init)()){test::startup=init;}
inline void AddDisposeFunction(void(*close)()){test::cleanup=close;}
inline void Log(const char* fmt,...){
    char s[400]{};
    va_list ap;va_start(ap,fmt);vsnprintf(s,sizeof(s),fmt,ap);va_end(ap);
    test::log+=s;test::log+="\n";
}
}
namespace Graphics { namespace RenderUtils {
inline test::Device* GetDevice(){static test::Device device;return &device;}
}}
namespace Graphics {
struct IRenderer{
    struct Data{int width=0,height=0,mouseX=0,mouseY=0;} info;
    static IRenderer* Get(){static IRenderer r;return &r;}
    Data& GetScreenInfo(){return info;}
};
}
namespace UTFWin {
struct IWindowManager {
    static IWindowManager* Get(){static IWindowManager wm;return test::managerPresent?&wm:nullptr;}
    model::Root* GetMainWindow(){return test::rootPresent?&test::root:nullptr;}
};
}
namespace ArgScript {
struct Line{};
enum class DescriptionMode{ Basic };
struct ICommand {
    virtual ~ICommand()=default;
    virtual const char* GetDescription(DescriptionMode) const=0;
    virtual void ParseLine(const Line&)=0;
};
}
using UpdateMessageListenerPtr=void(*)();
namespace App {
struct Canvas {
    bool fullscreen=false;
    bool mbInMovingSizeLoop=false,mbInSizingLoop=false,mbInMovingLoop=false;
    int mnLastMouseX=0,mnLastMouseY=0;
    void GetClientArea(RECT& r){r=test::client;}
    static Canvas* Get(){static Canvas c;return &c;}
    HWND GetWindow(){return test::h;}
    bool IsFullscreen()const{return fullscreen;}
};
struct ICheatManager {
    std::unique_ptr<ArgScript::ICommand> cmd;
    static ICheatManager* Get(){static ICheatManager c;return &c;}
    ArgScript::ICommand* GetCheat(const char* key){assert(!std::strcmp(key,"fixmouse"));return cmd.get();}
    void AddCheat(const char* key,ArgScript::ICommand* value){assert(!GetCheat(key));cmd.reset(value);}
};
struct IMessageManager{static IMessageManager* Get(){static IMessageManager mm;return &mm;}};
inline void ConsolePrintF(const char* line){test::console+=line;}
inline auto AddUpdateFunction(void(*cb)()){return test::update=cb;}
inline void RemoveUpdateFunction(UpdateMessageListenerPtr){test::update=nullptr;}
}
