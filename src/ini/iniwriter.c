#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

int INIWrite(FILE *fp, const CONFIGURE *pConfig)
{
    if (fp == NULL || pConfig == NULL)
    {
        return 0;
    }

    FILE *tmp = NULL;
    FILE *out = tmpfile();
    if (out == NULL) return 0;

    wchar_t *result = NULL;
    wchar_t buf[1024] = { 0 };

    int sereved = 0;

    int curSectionIndex = -1;

    int **statusMat = initStatusMat(pConfig);
    if (statusMat == NULL) return 0;

    while ((result = fgetws(buf, _countof(buf), fp)) != NULL || sereved)
    {
        wchar_t *line = buf;
        if (existsSentinel(buf) == NULL && !feof(fp))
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

        if (tmp != NULL && sereved)
        {
            if (result != NULL) fputws(line, tmp);
            fseek(tmp, 0L, SEEK_END);
            size_t lineSize = ftell(tmp);
            line = malloc(lineSize + sizeof(wchar_t));
            if (line == NULL)
            {
                freeStatusMat(statusMat, pConfig);
                fclose(tmp);
                fclose(out);
                return 0;
            }

            rewind(tmp);
            fgetws(line, (lineSize / sizeof(wchar_t)) + 1, tmp);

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
            if (curSectionIndex != -1 && sumArray(statusMat[curSectionIndex], pConfig->sections[curSectionIndex].len) != 0)
            {
                for (int i = 0; i < pConfig->sections[curSectionIndex].len; ++i)
                {
                    if (statusMat[curSectionIndex][i] != 0)
                    {
                        N_PARAMETER *pParam = &pConfig->sections[curSectionIndex].params[i];
                        fwprintf(out, L"%s=%s\n", pParam->key, pParam->value);
                        statusMat[curSectionIndex][i] = 0;
                    }
                }
            }
            // check if the current line matches in pConfig
            if (pConfig->sections != NULL)
            {
                size_t nameSize = getSectionNameLen_(line) + 1;
                wchar_t *name = malloc(nameSize * sizeof(wchar_t));
                if (name == NULL)
                {
                    if (line != buf) free(line);
                    freeStatusMat(statusMat, pConfig);
                    if (tmp != NULL) fclose(tmp);
                    fclose(out);
                    return 0;
                }
                copySectionName_(name, nameSize, line);

                curSectionIndex = -1;
                for (int i = 0; i < pConfig->len; ++i)
                {
                    if (wcscmp(name, pConfig->sections[i].name) == 0)
                    {
                        curSectionIndex = i;
                        break;
                    }
                }
                free(name);
            }
        }
        else if (isValidParameter(line) && curSectionIndex != -1)
        {
            N_SECTION *pCurSec = &pConfig->sections[curSectionIndex];
            if (pCurSec != NULL && pCurSec->params != NULL)
            {
                size_t keySize = getParameterKeyLen_(line) + 1;
                wchar_t *key = malloc(keySize * sizeof(wchar_t));
                if (key == NULL)
                {
                    if (line != buf) free(line);
                    freeStatusMat(statusMat, pConfig);
                    if (tmp != NULL) fclose(tmp);
                    fclose(out);
                    return 0;
                }
                copyParameterKey_(key, keySize, line);

                // to search key
                int curParamIndex = -1;
                for (int i = 0; i < pCurSec->len; ++i)
                {
                    if (wcscmp(key, pCurSec->params[i].key) == 0)
                    {
                        curParamIndex = i;
                        break;
                    }
                }
                free(key);

                // to rewrite
                if (curParamIndex != -1)
                {
                    const wchar_t *valueTop = getParameterValueTop_(line);
                    const wchar_t *valueEnd = getTokenSentinel(line);
                    for (wchar_t *pos = line; pos < valueTop; ++pos)
                    {
                        fputwc(*pos, out);
                    }
                    fputws(pConfig->sections[curSectionIndex].params[curParamIndex].value, out);
                    fputws(valueEnd, out);

                    statusMat[curSectionIndex][curParamIndex] = 0;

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
        return 0;
    }

    for (int i = 0; i < pConfig->len; ++i)
    {
        int sum = sumArray(statusMat[i], pConfig->sections[i].len);
        if (sum == pConfig->sections[i].len)
        {
            fwprintf(out, L"[%s]\n", pConfig->sections[i].name);
        }
        if (sum != 0)
        {
            for (int j = 0; j < pConfig->sections[i].len; ++j)
            {
                if (statusMat[i][j] != 0)
                {
                    fwprintf(out, L"%s=%s\n", pConfig->sections[i].params[j].key, pConfig->sections[i].params[j].value);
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
    return 1;
}
