#include "Patch.h"
#include <cstdio>
#include <vector>
int main(){
 const size_t n=0x351c000;
 auto p=static_cast<unsigned char*>(VirtualAlloc(nullptr,n,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));if(!p)return 1;
 auto dos=reinterpret_cast<IMAGE_DOS_HEADER*>(p);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x80;
 auto nt=reinterpret_cast<IMAGE_NT_HEADERS64*>(p+0x80);nt->Signature=IMAGE_NT_SIGNATURE;nt->FileHeader.Machine=IMAGE_FILE_MACHINE_AMD64;nt->FileHeader.TimeDateStamp=0x5db99258;nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR64_MAGIC;nt->OptionalHeader.SizeOfImage=(DWORD)n;
 const unsigned char guard[]={0x48,0x8d,0x46,0x40,0x66,0xf,0xfe,0xcc,0x48,0xf,0x45,0xf0};memcpy(p+0x135c3,guard,12);
 const unsigned char ep[]={0x0f,0x28,0x70,0xb8,0x0f,0x28,0x78,0xc8};memcpy(p+0x137e3,ep,8);
 std::vector<unsigned char> original(p,p+n);
 if(PatchImage(p,n)!=Applied)return 2;
 for(size_t i=0;i<n;i++){unsigned char expected=original[i];if(i==0x135c3)expected=0x4c;if(i==0x135cb)expected=0x49;if(p[i]!=expected)return 3;}
 if(PatchImage(p,n)!=AlreadyApplied)return 4;
 memcpy(p,original.data(),n);p[0x135c5]^=1;auto snapshot=std::vector<unsigned char>(p,p+n);if(PatchImage(p,n)!=Unsupported || memcmp(p,snapshot.data(),n))return 5;
 memcpy(p,original.data(),n);nt->FileHeader.TimeDateStamp^=1;if(PatchImage(p,n)!=Unsupported)return 6;
 if(PatchImage(p,100)!=Unsupported || PatchImage(nullptr,0)!=Unsupported)return 7;
 VirtualFree(p,0,MEM_RELEASE);puts("PASS: exact two-byte repair, idempotence, altered code/version rejection, bounds, null image; game not executed.");return 0;
}
