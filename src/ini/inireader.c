#include "./inireader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <assert.h>

#include "inistructures.h"
#include "iniutils.h"

#define ERR_HANDLED

wchar_t errMsg[1024] = { 0 };

#ifdef __cplusplus
extern "C" {
#endif

const PARAMETER NULLPARAM = { NULL, NULL };
const SECTION NULLSECTION = { NULL, 0, 0, NULL };
const INICONFIGS NULLCONFIG = { 0, 0, NULL };

ERRMSG GetErrMsg()
{
    return errMsg;
}

void SetErrMsg(const wchar_t *msg, ...)
{
    va_list va;
    va_start(va, msg);
    _vsnwprintf_s(errMsg, 1024, 1023, msg, va);
    va_end(va);
}

void ClearErrMsg(void)
{
    errMsg[0] = '\0';
}

static void *resizeMem(size_t sizeofElement, size_t *nElements, void *src)
{
    size_t nSrc = *nElements;
    size_t nNew = nSrc + (nSrc >> 2);
    void *tmp = calloc(nNew, sizeofElement);
    if (tmp == NULL)
    {
        return NULL;
    }

    memcpy_s(tmp, nNew * sizeofElement, src, nSrc * sizeofElement);
    free(src);

    *nElements = nNew;
    return tmp;
}

static void scanINIParamLine(const char *line, INIPLA *pPla)
{
    const char *semicolon = strchr(line, ';');
    const char *equre = strchr(line, '=');
    const char *cr = strchr(line, '\r');
    const char *lf = strchr(line, '\n');
    const char *null = strchr(line, '\0');
    assert(null != NULL);

    pPla->lineStart = line;
    pPla->lineEnd = equre ? (semicolon ? (semicolon < equre ? line : semicolon) : (cr ? cr : (lf ? lf : null))) : line;
    pPla->nameEnd = equre ? (semicolon && semicolon < equre ? line : equre) : line;
    pPla->valStart = equre ? (semicolon && semicolon < equre ? line : equre + 1) : line;
    // if "line" is invalid, all PLA values are set to "line".
}

static void scanINISectionLine(const char *line, INISLA *pSla)
{
    const char *l_bracket = strchr(line, '[');
    const char *r_bracket = strchr(line, ']');
    const char *cr = strchr(line, '\r');
    const char *lf = strchr(line, '\n');
    const char *null = strchr(line, '\0');
    assert(null != NULL);

    pSla->lineStart = line;
    pSla->nameStart = l_bracket && r_bracket && l_bracket < r_bracket ? l_bracket + 1 : line;
    pSla->nameEnd = l_bracket && r_bracket && l_bracket < r_bracket ? r_bracket : line;
    pSla->lineEnd = l_bracket && r_bracket && l_bracket < r_bracket ? (cr ? cr : (lf ? lf : null)) : line;
}

static int hasNamePLA(const INIPLA *pPla)
{
    return (pPla->nameEnd - pPla->lineStart) > 0;
}
static int hasValuePLA(const INIPLA *pPla)
{
    return (pPla->lineEnd - pPla->valStart) > 0;
}
static int isValidPLA(const INIPLA *pPla)
{
    return (pPla->lineEnd - pPla->lineStart) > 0 && hasNamePLA(pPla);
}

static int hasNameSLA(const INISLA *pSla)
{
    return (pSla->nameEnd - pSla->nameStart) > 0;
}
static int isValidSLA(const INISLA *pSla)
{
    return (pSla->lineEnd - pSla->lineStart) > 0 && hasNameSLA(pSla);
}

void CreateSectionFromSLA(const INISLA *pSla, PSECTION pDstSection) ERR_HANDLED
{
    size_t default_n_alloc_params = 8;
    size_t len_name = SLA_NAME_LEN(pSla);
    SECTION section = {
        (char *)malloc((len_name + 1) * sizeof(char)),
        default_n_alloc_params,
        0,
        (PARAMS)calloc(default_n_alloc_params, sizeof(PARAMETER))
    };

    if (section.name == NULL || section.params == NULL)
    {
        if (section.name) free(section.name);
        if (section.params) free(section.params);

        SetErrMsg(L"Could not create a section because memory alloction failed.\nLine: %hs", pSla->lineStart);
        *pDstSection = NULLSECTION;
        return;
    }

    ptrdiff_t offset;
    for (offset = 0; (pSla->nameStart + offset) < pSla->nameEnd; offset++)
    {
        section.name[offset] = *(pSla->nameStart + offset);
    }
    section.name[offset] = '\0';

    ClearErrMsg();
    *pDstSection = section;
}

void CreateParameterFromPLA(const INIPLA *pPla, PPARAM pDstParam) ERR_HANDLED
{
    size_t len_name = PLA_NAME_LEN(pPla), len_val = PLA_VAL_LEN(pPla);
    PARAMETER param = {
        (char *)malloc((len_name + 1) * sizeof(char)),
        (char *)malloc((len_val + 1) * sizeof(char))
    };

    if (IsNullParam(param))
    {
        if (param.name) free(param.name);
        if (param.value) free(param.value);

        SetErrMsg(L"Could not create a parameter because memory allocation faild.\nLine: %hs", pPla->lineStart);
        *pDstParam = NULLPARAM;
        return;
    }

    ptrdiff_t offset = 0;

    for (offset = 0; (pPla->lineStart + offset) < pPla->nameEnd; offset++)
    {
        param.name[offset] = pPla->lineStart[offset];
    }
    param.name[offset] = '\0';

    for (offset = 0; (pPla->valStart + offset) < pPla->lineEnd; offset++)
    {
        param.value[offset] = pPla->valStart[offset];
    }
    param.value[offset] = '\0';

    ClearErrMsg();
    *pDstParam = param;
}

void FreeConfigs(PINICONFIGS pConfigs)
{
    for (int i = 0; i < pConfigs->n_sections; i++)
    {
        SECTION s = pConfigs->sections[i];
        free(s.name);
        PARAMS ps = s.params;
        for (int j = 0; j < s.n_params; j++)
        {
            free(ps[j].name);
            free(ps[j].value);
            ps[j] = NULLPARAM;
        }
        free(ps);
        s = NULLSECTION;
    }
    free(pConfigs->sections);
    *pConfigs = NULLCONFIG; 
}

void ReadINI(FILE *fp, PINICONFIGS pConfigs)
{
    char buf[1024];
    
    size_t n_alloc_secs = 8;

    PSECTION mem = (PSECTION)calloc(n_alloc_secs, sizeof(SECTION));
    if (mem == NULL)
    {
        SetErrMsg(L"Could not create a config object because memory allocation for sections failed.");
        *pConfigs = NULLCONFIG;
        return;
    }
    INICONFIGS cnf = {
        .n_alloc_sections = n_alloc_secs,
        .n_sections = 0,
        .sections = mem
    };

    *pConfigs = cnf;

    PSECTION pCurSection = NULL;
    while (fgets(buf, 1024, fp) != NULL)
    {
        switch (buf[0])
        {
        case ';':
        case ' ':
        case '\t':
        case '\r':
        case '\n':
            // ignore
            break;
        
        case '[':
        {
            INISLA sla = { 0, 0, 0, 0 };
            scanINISectionLine(buf, &sla);
            if (isValidSLA(&sla))
            {
                if (pConfigs->n_sections >= pConfigs->n_alloc_sections)
                {
                    void *tmp = resizeMem(sizeof(SECTION), &(pConfigs->n_alloc_sections), pConfigs->sections);
                    if (tmp == NULL)
                    {
                        SetErrMsg(L"Could not append a section because memory lacking occured.\nLine: %hs", buf);
                        FreeConfigs(pConfigs);
                        return;
                    }
                    pConfigs->sections = (SECTION *)tmp;
                }

                CreateSectionFromSLA(&sla, &(pConfigs->sections[pConfigs->n_sections]));
                if (IsNullSection(pConfigs->sections[pConfigs->n_sections]))
                {
                    // on Failed to allocate memories.
                    FreeConfigs(pConfigs);
                    return;
                }

                pCurSection = &(pConfigs->sections[pConfigs->n_sections]);
                (pConfigs->n_sections)++;
                break;
            }
        }

        default:
        {
            if (pCurSection == NULL)
            {
                break;
            }

            INIPLA pla = { 0, 0, 0, 0 };
            scanINIParamLine(buf, &pla);
            if (!isValidPLA(&pla))
            {
                break;
            }

            if (pCurSection->n_params >= pCurSection->n_alloc_params)
            {
                void *tmp = resizeMem(sizeof(PARAMETER), &(pCurSection->n_alloc_params), pCurSection->params);
                if (tmp == NULL)
                {
                    SetErrMsg(L"Could not append a parameter because memory lacking occurred.\nLine: %hs", buf);
                    FreeConfigs(pConfigs);
                    return;
                }
                pCurSection->params = (PARAMS)tmp;
            }

            CreateParameterFromPLA(&pla, &(pCurSection->params[pCurSection->n_params]));
            if (IsNullParam(pCurSection->params[pCurSection->n_params]))
            {
                // on Failed to allocate memories.
                FreeConfigs(pConfigs);
                return;
            }

            (pCurSection->n_params)++;
            break;
        }
        }
    }
}

const char *GetValue(const PINICONFIGS pConfigs, const char *section, const char *name)
{
    for (int i = 0; i < pConfigs->n_sections; i++)
    {
        if (section == NULL || strcmp(pConfigs->sections[i].name, section) == 0)
        {
            for (int j = 0; j < pConfigs->sections[i].n_params; j++)
            {
                if (strcmp(pConfigs->sections[i].params[j].name, name) == 0)
                {
                    return pConfigs->sections[i].params[j].value;
                }
            }
        }
    }
    return NULL;
}

int INIRead(FILE *fp, CONFIGURE *pConfig)
{
    if (fp == NULL || pConfig == NULL || !initConfigure(pConfig))
    {
        return 0;
    }

    int sereved = 0;
    wchar_t buf[1024];
    FILE *tmp = NULL;
    N_SECTION *pCurSection = NULL;
    wchar_t *result = NULL;

    while ((result = fgetws(buf, _countof(buf), fp)) != NULL || sereved)
    {
        wchar_t *token = buf;
        if (existsSentinel(buf) == NULL && feof(fp) == 0)
        {
            sereved = 1;
            if (tmp == NULL)
            {
                tmp = tmpfile();
                if (tmp == NULL)
                {
                    freeConfigure(pConfig);
                    return 0;
                }
            }
            fputws(buf, tmp);
            buf[0] = L'\0';
            continue;
        }

        if (tmp != NULL && sereved)
        {
            if (result != NULL) fputws(buf, tmp);
            fseek(tmp, 0L, SEEK_END);
            size_t lineSize = ftell(tmp);
            token = malloc(lineSize + sizeof(wchar_t));
            if (token == NULL)
            {
                fclose(tmp);
                freeConfigure(pConfig);
                return 0;
            }
            rewind(tmp);
            fgetws(token, (lineSize / sizeof(wchar_t)) + 1, tmp);
            fclose(tmp);
            tmp = NULL;
            sereved = 0;
        }

        if (isEmptyLine(token) || isCommentLine(token))
        {
            if (token != buf) free(token);
            buf[0] = L'\0';

            continue;
        }
        else if (isValidSection(token))
        {
            if (pConfig->len >= pConfig->count)
            {
                if (!resizeSections(pConfig))
                {
                    if (token != buf) free(token);
                    freeConfigure(pConfig);
                    return 0;
                }
            }
            pCurSection = &pConfig->sections[pConfig->len];
            if (!initSection(pCurSection, getSectionNameLen_(token) + 1))
            {
                if (token != buf) free(token);
                freeConfigure(pConfig);
                return 0;
            }
            copySectionName_(pCurSection->name, getSectionNameLen_(token) + 1, token);
            ++pConfig->len;
        }
        else if (isValidParameter(token))
        {
            if (pCurSection == NULL)
            {
                pCurSection = &pConfig->sections[pConfig->len];
                if (!initSection(pCurSection, 1))
                {
                    if (token != buf) free(token);
                    freeConfigure(pConfig);
                    return 0;
                }
                copySectionName_(pCurSection->name, 1, L"");
                ++pConfig->len;
            }

            if (pCurSection->len >= pCurSection->count)
            {
                if (!resizeParameters(pCurSection))
                {
                    if (token != buf) free(token);
                    freeConfigure(pConfig);
                    return 0;
                }
            }
            N_PARAMETER *pCurParam = &pCurSection->params[pCurSection->len];
            if (!initParameter(pCurParam, getParameterKeyLen_(token) + 1, getParameterValueLen_(token) + 1))
            {
                if (token != buf) free(token);
                freeConfigure(pConfig);
                return 0;
            }
            copyParameterKey_(pCurParam->key, getParameterKeyLen_(token) + 1, token);
            copyParameterValue_(pCurParam->value, getParameterValueLen_(token) + 1, token);
            ++pCurSection->len;
        }

        if (token != buf) free(token);
        buf[0] = L'\0';
    }
    //     if (isSection(token))
    //     {
    //         if (pConfig->len >= pConfig->count)
    //         {
    //             if (!resizeSections(pConfig))
    //             {
    //                 if (token != buf) free(token);
    //                 freeConfigure(pConfig);
    //                 return 0;
    //             }
    //         }
    //         pCurSection = &pConfig->sections[pConfig->len];
    //         if (!initSection(pCurSection, getSectionNameLen(token) + 1))
    //         {
    //             if (token != buf) free(token);
    //             freeConfigure(pConfig);
    //             return 0;
    //         }
    //         copySectionName(pCurSection->name, getSectionNameLen(token) + 1, token);
    //         ++pConfig->len;
    //     }
    //     else if (isParameter(token))
    //     {
    //         if (pCurSection == NULL)
    //         {
    //             pCurSection = &pConfig->sections[pConfig->len];
    //             if (!initSection(pCurSection, 1))
    //             {
    //                 if (token != buf) free(token);
    //                 free(pConfig);
    //                 return 0;
    //             }
    //             copySectionName(pCurSection->name, 1, L"");
    //             ++pConfig->len;
    //         }

    //         if (pCurSection->len >= pCurSection->count)
    //         {
    //             if (!resizeParameters(pCurSection))
    //             {
    //                 if (token != buf) free(token);
    //                 freeConfigure(pConfig);
    //                 return 0;
    //             }
    //         }
    //         N_PARAMETER *pCurParam = &pCurSection->params[pCurSection->len];
    //         if (!initParameter(pCurParam, getParameterKeyNameLen(token) + 1, getParameterValueNameLen(token) + 1))
    //         {
    //             if (token != buf) free(token);
    //             freeConfigure(pConfig);
    //             return 0;
    //         }
    //         copyKeyName(pCurParam->key, getParameterKeyNameLen(token) + 1, token);
    //         copyValueName(pCurParam->value, getParameterValueNameLen(token) + 1, token);
    //         ++pCurSection->len;
    //     }
        
    //     if (token != buf) free(token);
    //     buf[0] = L'\0';
    // }
    
    if (tmp != NULL)
    {
        fclose(tmp);
        tmp = NULL;
    }

    if (ferror(fp))
    {
        freeConfigure(pConfig);
        return 0;
    }

    return 1;
}

#ifdef __cplusplus
}
#endif
