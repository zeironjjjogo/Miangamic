#pragma once
#include <Windows.h>
#include "inireader.h"

#ifdef _DEBUG
#define DBG_STATIC
int getPreffered(const wchar_t *fileLangTag, const PCZZWSTR langsPreffered, size_t nLangs);
#else
#define DBG_STATIC static
#endif

ERRMSG InitializeI18n(void);
void UninitializeI18n(void);
const wchar_t *GetI18nText(wchar_t *buf, size_t n_strBuf, const char *section, const char *key);
