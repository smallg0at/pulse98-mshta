/*
SPDX-License-Identifier: LicenseRef-MITNC-1.1
Rights-Reserved: TDM reserved under EU 2019/790 Art. 4(3), subject to LICENSE

MEMINFO.EXE - tiny Win98/Win32 memory probe for Pulse 98 English Edition.
No C runtime: imports kernel32 only, writes ASCII key=value lines to the
file given as argv[1] (or %TEMP%\PULSE98M.TMP when no argument is given).

Build (x86, no CRT):
  cl /nologo /c /O1 /Os /GS- /GR- /EHs-c- /Zl meminfo.c
  link /NODEFAULTLIB /SUBSYSTEM:WINDOWS /ENTRY:entry /OPT:REF
       /DYNAMICBASE:NO /NXCOMPAT:NO /SAFESEH:NO
       meminfo.obj kernel32.lib /OUT:MEMINFO.EXE
After linking, set PE optional header OS/Image/Subsystem versions to 4.0 and
DllCharacteristics to 0 so old Win9x loaders accept the image.
*/

typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef int BOOL;
typedef long LONG;
typedef void *HANDLE;
typedef void *HMODULE;
typedef void *LPVOID;
typedef const char *LPCSTR;
typedef char *LPSTR;

#define WINAPI __stdcall
#define DllImport __declspec(dllimport)
#define TRUE 1
#define FALSE 0
#define INVALID_HANDLE_VALUE ((HANDLE)(LONG)-1)
#define GENERIC_WRITE 0x40000000UL
#define CREATE_ALWAYS 2
#define FILE_ATTRIBUTE_NORMAL 0x80
#define PROCESS_QUERY_INFORMATION 0x0400
#define PROCESS_VM_READ 0x0010
#define PROCESS_QUERY_LIMITED_INFORMATION 0x1000
#define TH32CS_SNAPPROCESS 0x00000002
#define MAX_PATH 260

DllImport void WINAPI GlobalMemoryStatus(LPVOID lpBuffer);
DllImport HMODULE WINAPI LoadLibraryA(LPCSTR lpLibFileName);
DllImport HMODULE WINAPI GetModuleHandleA(LPCSTR lpModuleName);
DllImport LPVOID WINAPI GetProcAddress(HMODULE hModule, LPCSTR lpProcName);
DllImport HANDLE WINAPI OpenProcess(DWORD dwDesiredAccess, BOOL bInheritHandle, DWORD dwProcessId);
DllImport BOOL WINAPI CloseHandle(HANDLE hObject);
DllImport HANDLE WINAPI CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPVOID lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
DllImport BOOL WINAPI WriteFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToWrite, DWORD *lpNumberOfBytesWritten, LPVOID lpOverlapped);
DllImport LPSTR WINAPI GetCommandLineA(void);
DllImport DWORD WINAPI GetTempPathA(DWORD nBufferLength, LPSTR lpBuffer);
DllImport HANDLE WINAPI CreateToolhelp32Snapshot(DWORD dwFlags, DWORD th32ProcessID);
DllImport BOOL WINAPI Process32First(HANDLE hSnapshot, LPVOID lppe);
DllImport BOOL WINAPI Process32Next(HANDLE hSnapshot, LPVOID lppe);
DllImport DWORD WINAPI GetCurrentProcessId(void);
DllImport void WINAPI ExitProcess(DWORD uExitCode);

typedef struct {
    DWORD dwLength;
    DWORD dwMemoryLoad;
    DWORD dwTotalPhys;
    DWORD dwAvailPhys;
    DWORD dwTotalPageFile;
    DWORD dwAvailPageFile;
    DWORD dwTotalVirtual;
    DWORD dwAvailVirtual;
} MEMSTATUS32;

typedef struct {
    DWORD dwLength;
    DWORD dwMemoryLoad;
    unsigned __int64 ullTotalPhys;
    unsigned __int64 ullAvailPhys;
    unsigned __int64 ullTotalPageFile;
    unsigned __int64 ullAvailPageFile;
    unsigned __int64 ullTotalVirtual;
    unsigned __int64 ullAvailVirtual;
    unsigned __int64 ullAvailExtendedVirtual;
} MEMSTATUSEX;

typedef struct {
    DWORD dwSize;
    DWORD cntUsage;
    DWORD th32ProcessID;
    DWORD th32DefaultHeapID;
    DWORD th32ModuleID;
    DWORD cntThreads;
    DWORD th32ParentProcessID;
    LONG pcPriClassBase;
    DWORD dwFlags;
    char szExeFile[MAX_PATH];
} PROCENTRY;

typedef struct {
    DWORD cb;
    DWORD PageFaultCount;
    DWORD PeakWorkingSetSize;
    DWORD WorkingSetSize;
    DWORD QuotaPeakPagedPoolUsage;
    DWORD QuotaPagedPoolUsage;
    DWORD QuotaPeakNonPagedPoolUsage;
    DWORD QuotaNonPagedPoolUsage;
    DWORD PagefileUsage;
    DWORD PeakPagefileUsage;
} PMCOUNTERS;

typedef BOOL (WINAPI *PFN_GMSE)(MEMSTATUSEX *);
typedef BOOL (WINAPI *PFN_GPMI)(HANDLE, PMCOUNTERS *, DWORD);

static char g_buf[2048];
static DWORD g_len;
static char g_outPath[MAX_PATH];

void * __cdecl memset(void *dst, int val, unsigned int n)
{
    BYTE *p = (BYTE *)dst;
    while (n > 0) {
        *p++ = (BYTE)val;
        n--;
    }
    return dst;
}

static void add_ch(char c)
{
    if (g_len < (DWORD)(sizeof(g_buf) - 1)) {
        g_buf[g_len] = c;
        g_len++;
    }
}

static void add_str(const char *s)
{
    while (*s) {
        add_ch(*s);
        s++;
    }
}

static void add_u32(DWORD v)
{
    char tmp[12];
    int n = 0;
    if (v == 0) {
        add_ch('0');
        return;
    }
    while (v > 0 && n < 12) {
        tmp[n] = (char)('0' + (v % 10));
        v = v / 10;
        n++;
    }
    while (n > 0) {
        n--;
        add_ch(tmp[n]);
    }
}

static void add_kv(const char *key, DWORD v)
{
    add_str(key);
    add_ch('=');
    add_u32(v);
    add_ch('\r');
    add_ch('\n');
}

static DWORD bytes_to_kb(unsigned __int64 v)
{
    unsigned __int64 kb = v >> 10;
    if (kb > (unsigned __int64)0xFFFFFFFFUL) {
        return 0xFFFFFFFFUL;
    }
    return (DWORD)kb;
}

static void copy_str(char *dst, const char *src, DWORD max)
{
    DWORD i = 0;
    while (*src && i + 1 < max) {
        dst[i] = *src;
        i++;
        src++;
    }
    dst[i] = 0;
}

static void append_str(char *dst, const char *src, DWORD max)
{
    DWORD i = 0;
    DWORD j = 0;
    while (dst[i]) {
        i++;
    }
    while (src[j] && i + 1 < max) {
        dst[i] = src[j];
        i++;
        j++;
    }
    dst[i] = 0;
}

static void resolve_output_path(void)
{
    LPSTR p = GetCommandLineA();
    char *d;
    if (*p == '"') {
        p++;
        while (*p && *p != '"') {
            p++;
        }
        if (*p == '"') {
            p++;
        }
    } else {
        while (*p && *p != ' ' && *p != '\t') {
            p++;
        }
    }
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    g_outPath[0] = 0;
    if (*p) {
        d = g_outPath;
        if (*p == '"') {
            p++;
            while (*p && *p != '"' && d < g_outPath + MAX_PATH - 1) {
                *d++ = *p++;
            }
        } else {
            while (*p && *p != ' ' && *p != '\t' && d < g_outPath + MAX_PATH - 1) {
                *d++ = *p++;
            }
        }
        *d = 0;
    }
    if (!g_outPath[0]) {
        DWORD n = GetTempPathA(MAX_PATH - 16, g_outPath);
        if (n == 0 || n >= MAX_PATH - 16) {
            copy_str(g_outPath, "C:\\WINDOWS\\TEMP\\", MAX_PATH);
        } else if (g_outPath[n - 1] != '\\') {
            append_str(g_outPath, "\\", MAX_PATH);
        }
        append_str(g_outPath, "PULSE98M.TMP", MAX_PATH);
    }
}

static void collect_memory(void)
{
    MEMSTATUSEX mse;
    MEMSTATUS32 ms;
    HMODULE hKernel;
    PFN_GMSE pfnEx;
    DWORD load = 0;
    DWORD physTotal = 0;
    DWORD physAvail = 0;
    DWORD pageTotal = 0;
    DWORD pageAvail = 0;
    DWORD virtTotal = 0;
    DWORD virtAvail = 0;
    BOOL got = FALSE;

    hKernel = GetModuleHandleA("kernel32.dll");
    if (hKernel) {
        pfnEx = (PFN_GMSE)GetProcAddress(hKernel, "GlobalMemoryStatusEx");
        if (pfnEx) {
            memset(&mse, 0, sizeof(mse));
            mse.dwLength = sizeof(mse);
            if (pfnEx(&mse)) {
                load = mse.dwMemoryLoad;
                physTotal = bytes_to_kb(mse.ullTotalPhys);
                physAvail = bytes_to_kb(mse.ullAvailPhys);
                pageTotal = bytes_to_kb(mse.ullTotalPageFile);
                pageAvail = bytes_to_kb(mse.ullAvailPageFile);
                virtTotal = bytes_to_kb(mse.ullTotalVirtual);
                virtAvail = bytes_to_kb(mse.ullAvailVirtual);
                got = TRUE;
            }
        }
    }
    if (!got) {
        memset(&ms, 0, sizeof(ms));
        ms.dwLength = sizeof(ms);
        GlobalMemoryStatus(&ms);
        load = ms.dwMemoryLoad;
        physTotal = ms.dwTotalPhys >> 10;
        physAvail = ms.dwAvailPhys >> 10;
        pageTotal = ms.dwTotalPageFile >> 10;
        pageAvail = ms.dwAvailPageFile >> 10;
        virtTotal = ms.dwTotalVirtual >> 10;
        virtAvail = ms.dwAvailVirtual >> 10;
    }

    add_kv("ok", 1);
    add_kv("mem_load", load);
    add_kv("phys_total_kb", physTotal);
    add_kv("phys_avail_kb", physAvail);
    add_kv("page_total_kb", pageTotal);
    add_kv("page_avail_kb", pageAvail);
    add_kv("virt_total_kb", virtTotal);
    add_kv("virt_avail_kb", virtAvail);
}

static BOOL name_is_mshta(const char *name)
{
    const char *want = "mshta.exe";
    int i;
    for (i = 0; i < 10; i++) {
        char a = name[i];
        char b = want[i];
        if (a >= 'A' && a <= 'Z') {
            a = (char)(a + 32);
        }
        if (a != b) {
            return FALSE;
        }
        if (!a) {
            return TRUE;
        }
    }
    return TRUE;
}

static void collect_process(void)
{
    DWORD myPid = GetCurrentProcessId();
    DWORD parentPid = 0;
    DWORD firstMshta = 0;
    DWORD targetPid = 0;
    HANDLE snap;
    PROCENTRY pe;
    HMODULE hPsapi;
    PFN_GPMI pfn;
    HANDLE hProc;
    PMCOUNTERS pmc;
    BOOL ok;

    snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE || !snap) {
        add_kv("proc_available", 0);
        return;
    }
    memset(&pe, 0, sizeof(pe));
    pe.dwSize = sizeof(pe);
    if (Process32First(snap, &pe)) {
        do {
            if (pe.th32ProcessID == myPid) {
                parentPid = pe.th32ParentProcessID;
            }
            if (!firstMshta && name_is_mshta(pe.szExeFile)) {
                firstMshta = pe.th32ProcessID;
            }
        } while (Process32Next(snap, &pe));
    }
    CloseHandle(snap);

    if (parentPid) {
        snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap != INVALID_HANDLE_VALUE && snap) {
            memset(&pe, 0, sizeof(pe));
            pe.dwSize = sizeof(pe);
            if (Process32First(snap, &pe)) {
                do {
                    if (pe.th32ProcessID == parentPid && name_is_mshta(pe.szExeFile)) {
                        targetPid = parentPid;
                    }
                } while (Process32Next(snap, &pe));
            }
            CloseHandle(snap);
        }
    }
    if (!targetPid) {
        targetPid = firstMshta;
    }
    if (!targetPid) {
        add_kv("proc_available", 0);
        return;
    }

    hPsapi = LoadLibraryA("psapi.dll");
    if (!hPsapi) {
        add_kv("proc_available", 0);
        add_kv("proc_pid", targetPid);
        return;
    }
    pfn = (PFN_GPMI)GetProcAddress(hPsapi, "GetProcessMemoryInfo");
    if (!pfn) {
        add_kv("proc_available", 0);
        add_kv("proc_pid", targetPid);
        return;
    }

    hProc = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, targetPid);
    if (!hProc) {
        hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, targetPid);
    }
    if (!hProc) {
        add_kv("proc_available", 0);
        add_kv("proc_pid", targetPid);
        return;
    }
    memset(&pmc, 0, sizeof(pmc));
    pmc.cb = sizeof(pmc);
    ok = pfn(hProc, &pmc, sizeof(pmc));
    CloseHandle(hProc);
    if (!ok) {
        add_kv("proc_available", 0);
        add_kv("proc_pid", targetPid);
        return;
    }

    add_kv("proc_available", 1);
    add_kv("proc_pid", targetPid);
    add_kv("proc_ws_kb", pmc.WorkingSetSize >> 10);
    add_kv("proc_peak_ws_kb", pmc.PeakWorkingSetSize >> 10);
    add_kv("proc_private_kb", pmc.PagefileUsage >> 10);
    add_kv("proc_peak_private_kb", pmc.PeakPagefileUsage >> 10);
    add_kv("proc_faults", pmc.PageFaultCount);
}

void __stdcall entry(void)
{
    HANDLE hFile;
    DWORD written = 0;
    BOOL ok;

    g_len = 0;
    resolve_output_path();
    add_kv("version", 1);
    collect_memory();
    collect_process();

    hFile = CreateFileA(g_outPath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE || !hFile) {
        ExitProcess(2);
    }
    ok = WriteFile(hFile, g_buf, g_len, &written, 0);
    CloseHandle(hFile);
    if (!ok || written != g_len) {
        ExitProcess(3);
    }
    ExitProcess(0);
}
