#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <io.h>

#include "iniutils.h"
#include "inistructures.h"

int INIWriteValue(FILE *fp, const char *section, const char *name, const char *value)
{
    if (fp == NULL || section == NULL || name == NULL || value == NULL)
    {
        return 0;
    }

    char lineBuf[1024] = { 0 };
    char line2write[1024] = { 0 };

    _snprintf_s(line2write, _countof(line2write), _TRUNCATE, "%s=%s\n", name, value);

    FILE *tmp = tmpfile();
    if (tmp == NULL) return 0;

    int isTargetSection = 0;
    int isSevered = 0;
    while (fgets(lineBuf, _countof(lineBuf), fp) != NULL)
    {
        if (isSevered)
        {
            fputs(lineBuf, tmp);
            isSevered = strchr(lineBuf, '\n') != NULL;
            continue;
        }
        isSevered = strchr(lineBuf, '\n') != NULL;
        char *r_bracket = strchr(lineBuf, ']');
        if (lineBuf[0] == '[' && r_bracket != NULL)
        {
            if (isTargetSection)
            {
                fputs(line2write, tmp);
                isTargetSection = 0;
            }
            size_t sectionLen = strlen(section);
            size_t foundSectionNameLen = r_bracket - lineBuf - 1;
            isTargetSection = sectionLen == foundSectionNameLen && strncmp(section, lineBuf + 1, sectionLen) == 0;
        }
        else if (isTargetSection)
        {
            size_t nameLen = strlen(name);
            if (strncmp(name, lineBuf, nameLen) == 0 && lineBuf[nameLen] == '=')
            {
                fputs(line2write, tmp);
                isTargetSection = 0;
                continue;
            }
        }
        fputs(lineBuf, tmp);
    }

    rewind(fp);
    rewind(tmp);

    while (fgets(lineBuf, _countof(lineBuf), tmp) != NULL)
    {
        fputs(lineBuf, fp);
    }
    fclose(tmp);
    return 1;
}

int _findSection(const wchar_t *query, size_t queryLen, const CONFIGURE *pSec)
{
    if (query == NULL || pSec == NULL || pSec->sections == NULL)
    {
        return -1;
    }

    for (int i = 0; i < pSec->len; ++i)
    {
        if (wcsncmp(query, pSec->sections[i].name, queryLen) == 0)
        {
            return i;
        }
    }

    return -1;
}

int INIWrite(FILE *fp, const CONFIGURE *pConfig)
{
    if (fp == NULL || pConfig == NULL || pConfig->sections == NULL)
    {
        return 0;
    }

    wchar_t *result = NULL;
    wchar_t buf[1024] = { 0 };

    int **statusMat = initStatusMat(pConfig);
    if (statusMat == NULL) return 0;

    FILE *tmp = NULL;
    FILE *out = tmpfile();
    if (out == NULL) return 0;

    int sereved = 0;

    int curSectionIndex = -1;
    int endWithNewLine = 0;
    // check if the input configure has "" section
    for (int i = 0; i < pConfig->len; ++i)
    {
        if (pConfig->sections[i].name == NULL) continue;
        if (pConfig->sections[i].name[0] == L'\0')
        {
            curSectionIndex = i;
        }
    }

    while ((result = fgetws(buf, _countof(buf), fp)) != NULL || sereved)
    {
        wchar_t *line = buf;
        
        endWithNewLine = existsSentinel(buf) != NULL;

        // when line severed
        if (!endWithNewLine && !feof(fp))
        {
            if (tmp == NULL)
            {
                tmp = tmpfile();
                if (tmp == NULL)
                {
                    freeStatusMat(statusMat, pConfig);
                    fclose(out);
                    return 0;
                }
            }
            fputws(line, tmp);

            sereved = 1;
            buf[0] = L'\0';
            continue;
        }

        // when exists severed line and this buffer ends with some sentinel.
        if (tmp != NULL && sereved)
        {
            if (result != NULL) fputws(line, tmp);
            fseek(tmp, 0L, SEEK_END);
            size_t lineSize = ftell(tmp) + sizeof(wchar_t);
            line = malloc(lineSize);
            if (line == NULL)
            {
                freeStatusMat(statusMat, pConfig);
                fclose(tmp);
                fclose(out);
                return 0;
            }

            rewind(tmp);
            fgetws(line, lineSize / sizeof(wchar_t), tmp);

            sereved = 0;
            fclose(tmp);
            tmp = NULL;
        }

        if (isEmptyLine(line) || isCommentLine(line))
        {
        }
        else if (isValidSection(line))
        {
            // if the selected section has non written parameters, writes them.
            if (curSectionIndex != -1)
            {
                int *statusArr = statusMat[curSectionIndex];
                N_SECTION *pCurSec = &pConfig->sections[curSectionIndex];

                if (pCurSec->params != NULL && sumArray(statusArr, pCurSec->len) != 0)
                {
                    for (int i = 0; i < pCurSec->len; ++i)
                    {
                        if (statusArr[i] != 0)
                        {
                            N_PARAMETER *pParam = &pCurSec->params[i];
                            fwprintf(out, L"%ls=%ls\n", pParam->key, pParam->value);
                            statusArr[i] = 0;
                        }
                    }
                }
            }

            // check if the current line matches in pConfig
            if (pConfig->sections != NULL)
            {
                curSectionIndex = -1;
                const wchar_t *sectionNameTop = getSectionNameTop(line);
                size_t sectionNameLen = getSectionNameLen_(line);
                for (int i = 0; i < pConfig->len; ++i)
                {
                    if (
                        wcslen(pConfig->sections[i].name) == sectionNameLen &&
                        wcsncmp(pConfig->sections[i].name, sectionNameTop, sectionNameLen) == 0
                    )
                    {
                        curSectionIndex = i;
                        break;
                    }
                }
            }
        }
        else if (isValidParameter(line) && curSectionIndex != -1)
        {
            N_SECTION *pCurSec = &pConfig->sections[curSectionIndex];
            if (pCurSec->params != NULL)
            {
                int curParamIndex = -1;
                const wchar_t *keyTop = getParameterKeyTop(line);
                size_t keyLen = getParameterKeyLen_(line);
                for (int j = 0; j < pCurSec->len; ++j)
                {
                    if (
                        wcslen(pCurSec->params[j].key) == keyLen &&
                        wcsncmp(pCurSec->params[j].key, keyTop, keyLen) == 0
                    )
                    {
                        curParamIndex = j;
                        break;
                    }
                }

                // to rewrite
                if (curParamIndex != -1)
                {
                    int *statusFlag = &statusMat[curSectionIndex][curParamIndex];
                    N_PARAMETER *pParam = &pCurSec->params[curParamIndex];

                    const wchar_t *valueTop = getParameterValueTop_(line);
                    const wchar_t *valueEnd = getTokenSentinel(line);
                    for (wchar_t *pos = line; pos < valueTop; ++pos)
                    {
                        fputwc(*pos, out);
                    }
                    fputws(pParam->value, out);
                    fputws(valueEnd, out);

                    *statusFlag = 0;

                    if (line != buf) free(line);
                    buf[0] = L'\0';
                    continue;
                }
            }
        }
        
        fputws(line, out);
        if (line != buf) free(line);
        buf[0] = L'\0';
    }

    if (tmp != NULL)
    {
        fclose(tmp);
        tmp = NULL;
    }

    if (ferror(fp))
    {
        freeStatusMat(statusMat, pConfig);
        fclose(out);
        return 0;
    }

    if (!endWithNewLine)
    {
        fputwc(L'\n', out);
    }

    if (curSectionIndex != -1)
    {
        N_SECTION *pSec = &pConfig->sections[curSectionIndex];
        int sum = sumArray(statusMat[curSectionIndex], pSec->len);
        if (sum != 0)
        {
            for (int j = 0; j < pSec->len; ++j)
            {
                if (statusMat[curSectionIndex][j] != 0)
                {
                    fwprintf(out, L"%ls=%ls\n", pSec->params[j].key, pSec->params[j].value);
                    statusMat[curSectionIndex][j] = 0;
                }
            }
        }
    }

    for (int i = 0; i < pConfig->len; ++i)
    {
        int sum = sumArray(statusMat[i], pConfig->sections[i].len);
        if (sum == pConfig->sections[i].len)
        {
            fwprintf(out, L"[%ls]\n", pConfig->sections[i].name);
        }
        if (sum != 0)
        {
            for (int j = 0; j < pConfig->sections[i].len; ++j)
            {
                if (statusMat[i][j] != 0)
                {
                    fwprintf(out, L"%ls=%ls\n", pConfig->sections[i].params[j].key, pConfig->sections[i].params[j].value);
                    statusMat[i][j] = 0;
                }
            }
        }
    }

    freeStatusMat(statusMat, pConfig);

    fseek(out, 0L, SEEK_END);

    wchar_t xbuf[1024] = { 0 };

    rewind(out);
    rewind(fp);

    while (fgetws(xbuf, _countof(xbuf), out) != NULL)
    {
        fputws(xbuf, fp);
    }
    fflush(fp);

    int fd = _fileno(fp);
    errno_t err = _chsize_s(fd, ftell(fp));
    if (err != 0)
    {
        fclose(out);
        return 0;
    }

    fclose(out);

    return 1;
}
