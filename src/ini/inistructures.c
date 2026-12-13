#include "inistructures.h"

#include <stdlib.h>

#include "iniutils.h"

int initParameter(N_PARAMETER *pParam, size_t keySizeInWords, size_t valueSizeInWords)
{
    if (pParam == NULL)
    {
        return 0;
    }

    pParam->key = NULL;
    pParam->value = NULL;

    pParam->key = malloc(keySizeInWords * sizeof(wchar_t));
    if (pParam->key == NULL)
    {
        return 0;
    }

    pParam->value = malloc(valueSizeInWords * sizeof(wchar_t));
    if (pParam->value == NULL)
    {
        free(pParam->key);
        pParam->key = NULL;
        return 0;
    }

    return 1;
}

int initSection(N_SECTION *pSec, size_t nameSizeInWords)
{
    if (pSec == NULL)
    {
        return 0;
    }

    pSec->name = NULL;
    pSec->count = 0;
    pSec->len = 0;
    pSec->params = NULL;

    pSec->name = malloc(nameSizeInWords * sizeof(wchar_t));
    if (pSec->name == NULL)
    {
        return 0;
    }
    
    pSec->count = 4;
    pSec->params = calloc(pSec->count, sizeof(N_PARAMETER));
    if (pSec->params == NULL)
    {
        free(pSec->name);
        pSec->count = 0;
        return 0;
    }
    
    return 1;
}

int initConfigure(CONFIGURE *pCnf)
{
    if (pCnf == NULL)
    {
        return 0;
    }

    pCnf->count = 0;
    pCnf->len = 0;
    pCnf->sections = NULL;

    pCnf->count = 4;
    pCnf->sections = calloc(pCnf->count, sizeof(N_SECTION));
    if (pCnf->sections == NULL)
    {
        pCnf->count = 0;
        return 0;
    }

    return 1;
}

int resizeParameters(N_SECTION *pSec)
{
    if (pSec->count <= 0)
    {
        return 0;
    }

    size_t newCount = pSec->count + (pSec->count >> 1);
    N_PARAMETER *newPtr = calloc(newCount, sizeof(N_PARAMETER));
    if (newPtr == NULL)
    {
        return 0;
    }

    errno_t err = memcpy_s(newPtr, newCount * sizeof(N_PARAMETER), pSec->params, pSec->count * sizeof(N_PARAMETER));
    if (err != 0)
    {
        free(newPtr);
        return 0;
    }

    free(pSec->params);
    pSec->count = newCount;
    pSec->params = newPtr;

    return 1;
}

int resizeSections(CONFIGURE *pCnf)
{
    if (pCnf == NULL)
    {
        return 0;
    }

    size_t newCount = pCnf->count + (pCnf->count >> 1);
    N_SECTION *newPtr = calloc(newCount, sizeof(N_SECTION));
    if (newPtr == NULL)
    {
        return 0;
    }

    errno_t err = memcpy_s(newPtr, newCount * sizeof(N_SECTION), pCnf->sections, pCnf->count * sizeof(N_SECTION));
    if (err != 0)
    {
        free(newPtr);
        return 0;
    }

    free(pCnf->sections);
    pCnf->count = newCount;
    pCnf->sections = newPtr;

    return 1;
}

void freeParameter(N_PARAMETER *pParam)
{
    if (pParam == NULL) return;
    if (pParam->key != NULL)
    {
        free(pParam->key);
        pParam->key = NULL;
    }
    if (pParam->value != NULL)
    {
        free(pParam->value);
        pParam->value = NULL;
    }
}

void freeSection(N_SECTION *pSec)
{
    if (pSec == NULL) return;
    if (pSec->name != NULL)
    {
        free(pSec->name);
        pSec->name = NULL;
    }
    if (pSec->params != NULL)
    {
        for (size_t i = 0; i < pSec->count; ++i)
        {
            freeParameter(&pSec->params[i]);
        }

        free(pSec->params);

        pSec->count = 0;
        pSec->len = 0;
        pSec->params = NULL;
    }
}

void freeConfigure(CONFIGURE *pCnf)
{
    if (pCnf == NULL) return;
    if (pCnf->sections != NULL)
    {
        for (size_t i = 0; i < pCnf->count; ++i)
        {
            freeSection(&pCnf->sections[i]);
        }

        free(pCnf->sections);

        pCnf->count = 0;
        pCnf->len = 0;
        pCnf->sections = NULL;
    }
}

void printParameter(N_PARAMETER *pParam)
{
    if (pParam == NULL)
    {
        wprintf(L"\t\tNULL\n");
        return;
    }

    wprintf(L"\t\t\"%s\" = \"%s\"\n", pParam->key, pParam->value);
}

void printSection(N_SECTION *pSection)
{
    if (pSection == NULL)
    {
        wprintf(L"\tNULL");
        return;
    }

    wprintf(L"\t[%s] (count = %zu; len = %zu;) {\n", pSection->name, pSection->count, pSection->len);

    if (pSection->params == NULL)
    {
        wprintf(L"\tNULL\n\t}\n");
        return;
    }

    for (int i = 0; i < pSection->len; ++i)
    {
        printParameter(pSection->params + i);
    }

    wprintf(L"\t}\n");
}

void printConfigure(CONFIGURE *pCnf)
{
    if (pCnf == NULL)
    {
        wprintf(L"NULL\n");
        return;
    }

    wprintf(L"(count = %zu; len = %zu;) {\n", pCnf->count, pCnf->len);

    if (pCnf->sections == NULL) 
    {
        wprintf(L"NULL\n}\n");
        return;
    }

    for (int i = 0; i < pCnf->len; ++i)
    {
        printSection(pCnf->sections + i);
    }

    wprintf(L"}\n");
}

int **initStatusMat(const CONFIGURE *pCnf)
{
    int **mat = calloc(pCnf->len, sizeof(int *));
    if (mat != NULL)
    {
        for (int i = 0; i < pCnf->len; ++i)
        {
            mat[i] = calloc(pCnf->sections[i].len, sizeof(int));
            if (mat[i] == NULL)
            {
                for (int k = 0; k < i; ++k)
                {
                    free(mat[i]);
                    mat[i] = NULL;
                }
                free(mat);
                return NULL;
            }
            for (int j = 0; j < pCnf->sections[i].len; ++j)
            {
                mat[i][j] = 1;
            }
        }
    }
    return mat;
}

void freeStatusMat(int **statusMat, const CONFIGURE *pCnf)
{
    for (int i = 0; i < pCnf->len; ++i)
    {
        free(statusMat[i]);
        statusMat[i] = NULL;
    }
    free(statusMat);
    statusMat = NULL;
}

int sumArray(int *arr, size_t len)
{
    if (arr == NULL) return 0;
    int sum = 0;
    for (int i = 0; i < len; ++i)
    {
        sum += arr[i];
    }
    return sum;
}

int pushParameter(N_SECTION *pSec, const wchar_t *key, const wchar_t *value)
{
    if (pSec->params == NULL)
    {
        return 0;
    }   

    if (pSec->len >= pSec->count && !resizeParameters(pSec))
    {
        return 0;
    }

    size_t keySize = wcslen(key) + 1;
    size_t valueSize = wcslen(value) + 1;

    N_PARAMETER *pParam = &pSec->params[pSec->len];

    pParam->key = NULL;
    pParam->value = NULL;

    pParam->key = malloc((keySize) * sizeof(wchar_t));
    if (pParam->key == NULL)
    {
        return 0;
    }

    pParam->value = malloc(valueSize * sizeof(wchar_t));
    if (pParam->value == NULL)
    {
        free(pParam->key);
        pParam->key = NULL;
        return 0;
    }
    errno_t err = 0;
    err = wcscpy_s(pParam->key, keySize, key);
    if (err != 0)
    {
        free(pParam->key);
        free(pParam->value);
        pParam->key = NULL;
        pParam->value = NULL;
        return 0;
    }
    err = wcscpy_s(pParam->value, valueSize, value);
    if (err != 0)
    {
        free(pParam->key);
        free(pParam->value);
        pParam->key = NULL;
        pParam->value = NULL;
        return 0;
    }

    ++pSec->len;

    return 1;
}

int pushSection(CONFIGURE *pCnf, const wchar_t *sectionName)
{
    if (pCnf == NULL || pCnf->sections == NULL || sectionName == NULL)
    {
        return 0;
    }

    if (pCnf->len >= pCnf->count && !resizeSections(pCnf))
    {
        return 0;
    }

    size_t sectionNameLen = wcslen(sectionName) + 1;

    N_SECTION *pSec = &pCnf->sections[pCnf->len];

    pSec->count = 4;
    pSec->len = 0;
    pSec->name = NULL;
    pSec->params = NULL;

    pSec->name = malloc(sectionNameLen * sizeof(wchar_t));
    if (pSec->name == NULL)
    {
        pSec->count = 0;
        return 0;
    }

    pSec->params = calloc(pSec->count, sizeof(N_PARAMETER));
    if (pSec->params == NULL)
    {
        free(pSec->name);
        pSec->count = 0;
        pSec->name = NULL;
        return 0;
    }

    errno_t err = wcscpy_s(pSec->name, sectionNameLen, sectionName);
    if (err != 0)
    {
        free(pSec->name);
        free(pSec->params);
        pSec->count = 0;
        pSec->name = NULL;
        pSec->params = NULL;
        return 0;
    }

    ++pCnf->len;

    return 1;
}

int findParameter(N_SECTION *pSec, const wchar_t *key)
{
    if (pSec == NULL || pSec->params == NULL || key == NULL)
    {
        return -1;
    }

    for (int j = 0; j < pSec->len; ++j)
    {
        if (wcscmp(pSec->params[j].key, key) == 0)
        {
            return j;
        }
    }
    return -1;
}

int findSection(CONFIGURE *pCnf, const wchar_t *section)
{
    if (pCnf == NULL || pCnf->sections == NULL || section == NULL)
    {
        return -1;
    }

    for (int i = 0; i < pCnf->len; ++i)
    {
        if (wcscmp(pCnf->sections[i].name, section) == 0)
        {
            return i;
    
        }
    }
    return -1;
}

int addParameter(CONFIGURE *pCnf, const wchar_t *section, const wchar_t *key, const wchar_t *value)
{
    if (pCnf == NULL || pCnf->sections == NULL || section == NULL)
    {
        return 0;
    }

    int secIdx = findSection(pCnf, section);
    if (secIdx == -1)
    {
        if (!pushSection(pCnf, section)) { return 0; }
        secIdx = pCnf->len - 1;
    }
    N_SECTION *pSec = &pCnf->sections[secIdx];

    int paramIdx = findParameter(pSec, key);
    if (paramIdx == -1)
    {
        return pushParameter(pSec, key, value);
    }
    N_PARAMETER *pParam = &pSec->params[paramIdx];
    size_t valueSize = wcslen(value) + 1;
    wchar_t *buf = malloc(valueSize * sizeof(wchar_t));
    if (buf == NULL)
    {
        return 0;
    }
    errno_t err = wcscpy_s(buf, valueSize, value);
    if (err != 0)
    {
        free(buf);
        return 0;
    }

    free(pParam->value);
    pParam->value = buf;

    return 1;
}

const wchar_t *getParameterValue(CONFIGURE *pCnf, const wchar_t *section, const wchar_t *key)
{
    if (pCnf == NULL || pCnf->sections == NULL || section == NULL || key == NULL)
    {
        return NULL;
    }

    int secIdx = findSection(pCnf, section);
    if (secIdx == -1)
    {
        return NULL;
    }

    N_SECTION *pSec = &pCnf->sections[secIdx];
    int paramIdx = findParameter(pSec, key);
    if (paramIdx == -1)
    {
        return NULL;
    }

    return pSec->params[paramIdx].value;
}
