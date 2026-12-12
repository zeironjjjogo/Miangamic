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
