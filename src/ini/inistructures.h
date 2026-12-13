#pragma once

#include <wchar.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct INIParameter
{
    wchar_t *key;
    wchar_t *value;
} N_PARAMETER;

typedef struct INISection
{
    wchar_t *name;
    size_t count;
    size_t len;
    N_PARAMETER *params;
} N_SECTION;

typedef struct INIConfigure
{
    size_t count;
    size_t len;
    N_SECTION *sections;
} CONFIGURE;

int initParameter(N_PARAMETER *pParam, size_t keySizeInWords, size_t valueSizeInWords);
int initSection(N_SECTION *pSec, size_t nameSizeInWords);
int initConfigure(CONFIGURE *pCnf);

int resizeParameters(N_SECTION *pSec);
int resizeSections(CONFIGURE *pCnf);

void freeParameter(N_PARAMETER *pParam);
void freeSection(N_SECTION *pSec);
void freeConfigure(CONFIGURE *pCnf);

void printParameter(N_PARAMETER *pParam);
void printSection(N_SECTION *pSection);
void printConfigure(CONFIGURE *pCnf);

int **initStatusMat(const CONFIGURE *pCnf);
void freeStatusMat(int **statusMat, const CONFIGURE *pCnf);
int sumArray(int *arr, size_t len);

int pushParameter(N_SECTION *pSec, const wchar_t *key, const wchar_t *value);
int pushSection(CONFIGURE *pCnf, const wchar_t *sectionName);

int findParameter(N_SECTION *pSec, const wchar_t *key);
int findSection(CONFIGURE *pCnf, const wchar_t *section);

int addParameter(CONFIGURE *pCnf, const wchar_t *section, const wchar_t *key, const wchar_t *value);
const wchar_t *getParameterValue(CONFIGURE *pCnf, const wchar_t *section, const wchar_t *key);
#ifdef __cplusplus
}
#endif
