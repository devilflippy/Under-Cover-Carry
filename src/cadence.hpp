#pragma once
#include <windows.h>
struct CadenceRoue {
    LARGE_INTEGER hz{}, dernier{};
    HANDLE timer{};
    ~CadenceRoue(){ if(timer) CloseHandle(timer); }
    void image(){
        if(!hz.QuadPart){
            QueryPerformanceFrequency(&hz);
            timer=CreateWaitableTimerExW(nullptr,nullptr,CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,TIMER_MODIFY_STATE|SYNCHRONIZE);
        }
        LARGE_INTEGER t{};
        QueryPerformanceCounter(&t);
        if(dernier.QuadPart && hz.QuadPart>0){
            const auto reste=hz.QuadPart/60-(t.QuadPart-dernier.QuadPart);
            if(reste>0 && reste<=hz.QuadPart/60){
                LARGE_INTEGER delai{};
                delai.QuadPart=-(reste*10000000/hz.QuadPart);
                if(timer && delai.QuadPart<0 && SetWaitableTimer(timer,&delai,0,nullptr,nullptr,FALSE))
                    WaitForSingleObject(timer,17);
                else Sleep((DWORD)(reste*1000/hz.QuadPart));
                QueryPerformanceCounter(&t);
            }
        }
        dernier=t;
    }
};
