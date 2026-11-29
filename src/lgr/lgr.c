#include "./lgr.h"

#include <Windows.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

const wchar_t *LGR_LEVEL_STRINGFIES[] = {
    L"DEBUG",
    L"INFO",
    L"WARNING",
    L"ERROR",
    L"CRITICAL"
};

const wchar_t *lgr_format = L"[%s] [%s@%d(%s)]: %s";

#ifdef __cplusplus
extern "C" {
#endif

int n_otgts = 0;
OTGT otgts[8] = { 0 };

static void fputwsLine(const wchar_t *str, FILE *fp)
{
    fputws(str, fp);
    fputwc(L'\n', fp);
}

int SetTargetOutputStream(LGR_LEVEL level, FILE *fp)
{
    if (n_otgts >= _countof(otgts)) return -1;
    otgts[n_otgts].flag.level = level;
    otgts[n_otgts].target.fp = fp;
    n_otgts++;
    return n_otgts - 1;
}

int SetTargetOutputFuction(LGR_LEVEL level, OTGT_FUNC func)
{
    if (n_otgts >= _countof(otgts)) return -1;
    otgts[n_otgts].flag.separated.lev = level;
    otgts[n_otgts].flag.separated.mode = 1;
    otgts[n_otgts].target.func = func;
    n_otgts++;
    return n_otgts - 1;
}

void CloseTargetOutputStream()
{
    for (int i = 0; i < n_otgts; i++)
    {
        otgts[i].flag.separated.mode == 1 ? fclose(otgts[i].target.fp) : 0;
    }
}

void LogMsgTgts(LGR_LEVEL level, const wchar_t *file, int line, const wchar_t *func, const wchar_t *msg)
{
    static wchar_t msgBuf[1024];
    _snwprintf_s(msgBuf, _countof(msgBuf), _TRUNCATE, lgr_format, LGR_LEVEL_STRINGFIES[level], file, line, func, msg);
    for (int i = 0; i < n_otgts; i++)
    {
        otgts[i].flag.separated.lev <= level ? (otgts[i].flag.separated.mode == 1 ? otgts[i].target.func(level, msgBuf) : (void)fputwsLine(msgBuf, otgts[i].target.fp)) : (void)0;
    }
}

void LogMsgTgtsF(LGR_LEVEL level, const wchar_t *file, int line, const wchar_t *func, const wchar_t *fmt, ...)
{
    static wchar_t msgBuf[1024];
    va_list va;
    va_start(va, fmt);
    _vsnwprintf_s(msgBuf, _countof(msgBuf), _TRUNCATE, fmt, va);
    va_end(va);
    LogMsgTgts(level, file, line, func, msgBuf);
}

void showLastWINAPIError(const wchar_t *msgFmt)
{
    wchar_t *msgBuf = NULL;
    DWORD err = GetLastError();
    if (FormatMessageW(
        FORMAT_MESSAGE_ALLOCATE_BUFFER |
        FORMAT_MESSAGE_FROM_SYSTEM | 
        FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        err,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        msgBuf,
        0,
        NULL
    ) == 0)
    {
        // LGR_LOGF(LGR_ERROR, L"Failed to format WINAPI error (code: %d). << \"%s\"", err, msgFmt);
        LGRFE(L"Failed to format WINAPI error (code: %d). << \"%s\"", err, msgFmt);
        return;
    }

    // LGR_LOGF(LGR_ERROR, msgFmt, msgBuf);
    if (msgFmt == NULL)
    {
        LGRE(msgBuf);
    }
    else
    {
        LGRFE(msgFmt, msgBuf);
    }
    
    LocalFree(msgBuf);
}

#ifdef __cplusplus
}
#endif
