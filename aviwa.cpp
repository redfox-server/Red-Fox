#include <jni.h>
#include <string>
#include <list>
#include <vector>
#include <string.h>
#include <pthread.h>
#include <thread>
#include <fstream>
#include <unistd.h>
#include <sys/mman.h>
#include <unwind.h>
#include <dlfcn.h>
#include <libgen.h>
#include <stdint.h>
#include <cstring>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono> 
#include <fcntl.h>
#include <sys/stat.h>
#include <cstddef>
#include <semaphore.h>
#include <stdint.h>
#include <sstream>
#include <stdarg.h>
#include <stdio.h>
#include <curl/curl.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <stdlib.h>
#include <cstdint>
#include <cstdio>
#include <stdbool.h>
#include "aviwa/Tools.h" 
#include "aviwa/Logger.h"
#include "aviwa/oxorany.cpp"
#include "aviwa/obfuscate.h"
#include "aviwa/Utils.h"
#include "aviwa/MemoryPatch.h"
#include <random> //
#include "Dobby64/Dobby.h"
#include "aviwa/Macros.h"
 
#define ARM64_SYSREG(reg0, reg1, reg2, reg3, op) (((reg0) & 0x1F) | (((reg1) & 0x1F) << 5) | (((reg2) & 0x7) << 10) | (((reg3) & 0xF) << 16) | (((op) & 0x7) << 20))

#ifdef __aarch64__
uint64_t _ReadStatusReg(uint64_t reg) 
{
    return 0;
}
#endif

auto ret = reinterpret_cast<uintptr_t>(__builtin_return_address(0));

using namespace std;
#define __int8 char
#define __int16 short
#define __int32 int
#define __int64 long long
#define _BYTE  uint8_t
#define _WORD  uint16_t
#define _DWORD uint32_t
#define _QWORD uint64_t
#define pkgName "com.pubg.imobile"
#define pkgName "com.pubg.krmobile"
#define pkgName "com.tencent.ig"
#pragma pack(1)
#define _aeabi_memcpy
#define j_operator
struct patch_t
{
    _BYTE nPatchType;
    DWORD dwAddress;
};
#pragma pack()

#include <stdio.h>
#include <dlfcn.h>

char *Offset;
using namespace std;
#define __int8 char
#define __int16 short
#define __int32 int
#define __int64 long long
#define _BYTE  uint8_t
#define _WORD  uint16_t
#define _DWORD uint32_t
#define _QWORD uint64_t

#define _BYTE  uint8_t
#define _WORD  uint16_t
#define _DWORD uint32_t
#define _QWORD uint64_t
#define _OWORD uint64_t

#define _BOOL8 uint64_t

DWORD TBlueBase = 0;
DWORD AntBase = 0;
DWORD BufferBase = 0;
DWORD HdmpveBase = 0;
DWORD roosterBase = 0;
DWORD roosterSize = 0;
DWORD roosterAlloc = 0;

DWORD EGLBase = 0;
DWORD EGLSize = 0;
DWORD EGLAlloc = 0;
DWORD NewBase = 0;
DWORD libcBase = 0;
DWORD libcSize = 0;
DWORD libcAlloc = 0;

DWORD libUE4Base = 0;
DWORD libanogsBase = 0;
DWORD libanortBase = 0;
DWORD libanogsAlloc = 0;
DWORD libUE4Alloc = 0;
unsigned int libanogsSize  = 0;
unsigned int libUE4Size  = 0;

typedef unsigned char BYTE;
#define targetLibName OBFUSCATE("libanogs.so")
#define targetLibName OBFUSCATE("libUE4.so")

constexpr const char DefineStr1[] = "00 00 80 D2 C0 03 5F D6"; 
constexpr const char RET[] = "C0 03 5F D6";            
constexpr const char NOP[] = "1F 20 03 D5";             
constexpr const char RET1[] = "01 00 80 D2 C0 03 5F D6"; 

size_t get_module_base(const char *libraryName) 
{
    FILE *mapsFile = fopen(oxorany("/proc/self/maps"), "r");
    if (mapsFile == nullptr) {
        return 0;
    }
    char line[256];
    size_t size = 0;
    uintptr_t startAddr = 0, endAddr = 0;
    while (fgets(line, sizeof(line), mapsFile))
    {
        if (strstr(line, libraryName))
        {
            sscanf(line, oxorany("%lx-%lx"), &startAddr, &endAddr);
            size = endAddr - startAddr;
            break;
        }
    }
    fclose(mapsFile);
    return size;
}

void *anogs_thread(void *) {
    LOGI(OBFUSCATE("libanogs.so"));
    do {
        sleep(1);
    } while (!isLibraryLoaded(targetLibName));
#if defined(__aarch64__) 
PATCH_LIB("libanogs.so","0x4F7414","C0 03 5F D6");
PATCH_LIB("libanogs.so","0x4F7274","C0 03 5F D6");
PATCH_LIB("libanogs.so","0x4F7174","C0 03 5F D6");
PATCH_LIB("libanogs.so","0x4F71B4","C0 03 5F D6");
PATCH_LIB("libanogs.so","0x213360 + 0x8","C0 03 5F D6");
PATCH_LIB("libanogs.so","0x4F780C","00 00 80 D2 C0 03 5F D6");
PATCH_LIB("libanogs.so","0x330494","00 00 80 D2 C0 03 5F D6");
#endif
 return NULL;
}
 
void *ue4_thread(void *) {
    LOGI(OBFUSCATE("libUE4.so"));
    do {
        sleep(1);
    } while (!isLibraryLoaded(targetLibName));
#if defined(__aarch64__) 
PATCH_LIB("libUE4.so", "0x76CA7A8", "00 00 80 D2 C0 03 5F D6"); 
#endif
 return NULL;
}

__attribute__((constructor)) void mainload() 
{
    pthread_t ptid;
    pthread_create(&ptid, NULL, anogs_thread, NULL);
    pthread_create(&ptid, NULL, ue4_thread, NULL);
}