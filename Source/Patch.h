// Made by Tiger Fury. Applies OpenSSL upstream fix 7123aa81 in memory.
#pragma once
#include <windows.h>
#include <cstring>
enum FixResult { Applied=1, AlreadyApplied=2, Unsupported=3, ProtectFailed=4, FinalizeFailed=5 };
inline FixResult PatchImage(unsigned char* image, size_t bytes) {
 if(!image || bytes<0x1000)return Unsupported;
 auto dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);
 if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<0 || size_t(dos->e_lfanew)>bytes-sizeof(IMAGE_NT_HEADERS64))return Unsupported;
 auto nt=reinterpret_cast<IMAGE_NT_HEADERS64*>(image+dos->e_lfanew);
 if(nt->Signature!=IMAGE_NT_SIGNATURE || nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_AMD64 || nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR64_MAGIC || nt->FileHeader.TimeDateStamp!=0x5db99258 || nt->OptionalHeader.SizeOfImage!=0x351c000 || bytes<0x351c000)return Unsupported;
 const unsigned char before[12]={0x48,0x8d,0x46,0x40,0x66,0xf,0xfe,0xcc,0x48,0xf,0x45,0xf0};
 unsigned char after[12];memcpy(after,before,12);after[0]=0x4c;after[8]=0x49;
 auto p=image+0x135c3;
 if(!memcmp(p,after,12))return AlreadyApplied;
 if(memcmp(p,before,12))return Unsupported;
 const unsigned char epilogue[]={0x0f,0x28,0x70,0xb8,0x0f,0x28,0x78,0xc8};
 if(memcmp(image+0x137e3,epilogue,sizeof(epilogue)))return Unsupported;
 DWORD old=0;
 if(!VirtualProtect(p,12,PAGE_EXECUTE_READWRITE,&old))return ProtectFailed;
 p[0]=0x4c;p[8]=0x49;
 DWORD unused=0;BOOL restored=VirtualProtect(p,12,old,&unused);
 BOOL flushed=FlushInstructionCache(GetCurrentProcess(),p,12);
 return restored&&flushed?Applied:FinalizeFailed;
}
