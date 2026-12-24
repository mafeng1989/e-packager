#include <windows.h>

struct CF2PARAM_COMPAT {
    DWORD dwSize;
    DWORD dwFileAttributes;
    DWORD dwFileFlags;
    DWORD dwSecurityQoS;
    LPSECURITY_ATTRIBUTES lpSecurityAttributes;
    HANDLE hTemplateFile;
};
extern "C" __declspec(dllexport) HANDLE WINAPI CreateFile2Compat(
    LPCWSTR lpFileName,
    DWORD dwDesiredAccess,
    DWORD dwShareMode,
    DWORD dwCreationDisposition,
    void* pCreateExParams)
{
    DWORD flags = 0;
    if (pCreateExParams) {
        auto* p = static_cast<CF2PARAM_COMPAT*>(pCreateExParams);
        flags = p->dwFileAttributes | p->dwFileFlags;
    }
    if (flags == 0) flags = FILE_ATTRIBUTE_NORMAL;
    return CreateFileW(lpFileName, dwDesiredAccess, dwShareMode, nullptr,
                       dwCreationDisposition, flags, nullptr);
}
