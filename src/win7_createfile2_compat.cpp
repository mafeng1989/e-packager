#include <windows.h>

// Windows 7 compatibility fallback for MSVC v145 static runtime import.
extern "C" HANDLE WINAPI CreateFile2Compat(
    LPCWSTR lpFileName,
    DWORD dwDesiredAccess,
    DWORD dwShareMode,
    DWORD dwCreationDisposition,
    LPCREATEFILE2_EXTENDED_PARAMETERS pCreateExParams)
{
    DWORD flags = 0;
    if (pCreateExParams) {
        flags = pCreateExParams->dwFileAttributes | pCreateExParams->dwFileFlags;
    }
    if (flags == 0) flags = FILE_ATTRIBUTE_NORMAL;
    return CreateFileW(lpFileName, dwDesiredAccess, dwShareMode, nullptr,
                       dwCreationDisposition, flags, nullptr);
}
