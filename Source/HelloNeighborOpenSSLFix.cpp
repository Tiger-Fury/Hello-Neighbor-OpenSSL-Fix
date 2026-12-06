// Made by Tiger Fury
#include "Patch.h"
static volatile LONG once=0;
static volatile LONG result=0;
extern "C" __declspec(dllexport) int GetFixStatus(){return int(result);}
extern "C" __declspec(dllexport) void InitializeASI(){
 if(InterlockedCompareExchange(&once,1,0))return;
 auto base=reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
 // The main module is an OS-mapped image; initial PE fields are readable here.
 auto dos=reinterpret_cast<IMAGE_DOS_HEADER*>(base);
 auto nt=reinterpret_cast<IMAGE_NT_HEADERS64*>(base+dos->e_lfanew);
 result=PatchImage(base,nt->OptionalHeader.SizeOfImage);
 OutputDebugStringW(result==Applied?L"HelloNeighborOpenSSLFix: applied upstream SHA repair":L"HelloNeighborOpenSSLFix: skipped or could not apply; inspect GetFixStatus");
}
BOOL WINAPI DllMain(HINSTANCE,DWORD reason,LPVOID){
 if(reason==DLL_PROCESS_ATTACH)InitializeASI();
 return TRUE;
}
