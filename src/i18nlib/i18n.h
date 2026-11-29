#pragma once
#include <Windows.h>
#include "inireader.h"

#ifdef __cplusplus
extern "C" {
#endif

ERRMSG InitializeI18n(void);
void UninitializeI18n(void);
const wchar_t *GetI18nText(wchar_t *buf, size_t n_strBuf, const char *section, const char *key);

#ifdef __cplusplus
}
#endif
