#include "dllutl.h"

#include <Windows.h>

#include "lgr/lgr.h"

size_t GetDLLPath(const wchar_t *dllName, wchar_t *dstPath, size_t sizeInWords)
{
    if (dllName == NULL || dstPath == NULL || sizeInWords <= 0)
    {
        return -1;
    }

    HMODULE hMod = GetModuleHandleW(dllName);
    if (hMod == NULL)
    {
        showLastWINAPIError(NULL);
        return -1;
    }

    DWORD len = GetModuleFileNameW(hMod, dstPath, sizeInWords);
    if (len == 0)
    {
        showLastWINAPIError(NULL);
        return -1;
    }
    return len;
}

bool GetDLLDir(const wchar_t *dllName, wchar_t *dstPath, size_t sizeInWords)
{
    if (dllName == NULL || dstPath == NULL || sizeInWords <= 0)
    {
        return false;
    }

    if (GetDLLPath(dllName, dstPath, sizeInWords) <= 0)
    {
        return false;
    }

    wchar_t *lastBackslash = wcsrchr(dstPath, L'\\');
    if (lastBackslash == NULL)
    {
        return false;
    }

    lastBackslash[1] = L'\0';
    return true;
}
