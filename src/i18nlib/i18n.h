#pragma once

#include "../ini/inireader.h"
#include <Windows.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef wchar_t FPNAME[MAX_PATH];
typedef FPNAME *LPFPNAME;

typedef struct {
    size_t n_elem;
    size_t n_alloc;
    LPFPNAME arr;
} FOUNDFILES;

ERRMSG InitializeI18n(const wchar_t *priorLangTag);
void UninitializeI18n(void);
const wchar_t *GetI18nText(wchar_t *buf, size_t n_strBuf, const char *section, const char *key);
const FOUNDFILES GetFoundFiles();
int GetSelectedFile();

#ifdef __cplusplus
}
#endif
