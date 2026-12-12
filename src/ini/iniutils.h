#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

inline const wchar_t *optionalOR(const wchar_t *x, const wchar_t *y) { return x != NULL ? x : y; }
inline const wchar_t *optionalIncrement(const wchar_t *p) { return p == NULL ? p : ++p; }
inline const wchar_t *getSectionSentinel(const wchar_t *token) { return wcschr(token, ']'); }
inline const wchar_t *getParameterKeySentinel(const wchar_t *token) { return wcschr(token, '='); }
inline const wchar_t *getParameterValueTop(const wchar_t *token) { return optionalIncrement(getParameterKeySentinel(token)); }
inline const wchar_t *getLineSentinel(const wchar_t *token) { return optionalOR(wcspbrk(token, L"\r\n"), token + wcslen(token)); }
inline const wchar_t *existsSentinel(const wchar_t *token) { return wcspbrk(token, L"\r\n"); }

// new functions
inline const wchar_t *getEmptyChars(void) { const static wchar_t *EMPTY_CHARS = L" \t\r\n"; return EMPTY_CHARS; };

inline const wchar_t *getLastMeaningfull(const wchar_t *token, const wchar_t *end) { for (const wchar_t *pos = end; pos > token; --pos) if (wcschr(getEmptyChars(), *(pos - 1)) == NULL) return pos; return end; }

inline size_t getEmptyRange(const wchar_t *line) { return wcsspn(line, getEmptyChars()); }
inline const wchar_t *getCommentTop(const wchar_t *line) { return wcschr(line, ';'); }
inline const wchar_t *getTokenTop(const wchar_t *line) { return line + getEmptyRange(line); }
inline const wchar_t *getTokenSentinel(const wchar_t *line) { return getLastMeaningfull(line, optionalOR(getCommentTop(line), getLineSentinel(line))); }

inline const int isValidSection(const wchar_t *line)
{ return (getTokenTop(line)[0] == L'[') && (getTokenSentinel(line)[-1] == L']'); }
inline const int isValidParameter(const wchar_t *line)
{ return getParameterKeySentinel(line) != NULL && getTokenTop(line) < getParameterKeySentinel(line) && getParameterValueTop(line) <= getTokenSentinel(line); }

inline const wchar_t *getSectionNameTop(const wchar_t *line) { return isValidSection(line) ? getTokenTop(line) + 1 : NULL; }
inline const wchar_t *getParameterKeyTop(const wchar_t *line) { return isValidParameter(line) ? getTokenTop(line) : NULL; }
inline const wchar_t *getParameterValueTop_(const wchar_t *line) { return isValidParameter(line) ? getTokenTop(getParameterValueTop(line)) : NULL; }

inline const wchar_t *getParameterKeySentinel_(const wchar_t *line) { return isValidParameter(line) ? getLastMeaningfull(line, getParameterKeySentinel(line)) : NULL; }

inline size_t getSectionNameLen_(const wchar_t *line) 
{ return isValidSection(line) ? getTokenSentinel(line) - getTokenTop(line) - 2 : 0; }
inline size_t getParameterKeyLen_(const wchar_t *line)
{ return isValidParameter(line) ? getParameterKeySentinel_(line) - getTokenTop(line) : 0; }
inline size_t getParameterValueLen_(const wchar_t *line)
{ return isValidParameter(line) ? getTokenSentinel(line) - getParameterValueTop(line) : 0; }

inline int isEmptyLine(const wchar_t *line)
{ return wcslen(line + getEmptyRange(line)) == 0; }
inline int isCommentLine(const wchar_t *line)
{ return getTokenTop(line)[0] == L';'; }


inline errno_t copySectionName_(wchar_t *dst, size_t dstSizeInWords, const wchar_t *line)
{ return isValidSection(line) ? wcsncpy_s(dst, dstSizeInWords, getSectionNameTop(line), getSectionNameLen_(line)) : (errno_t)(dst[0] = L'\0'); }
inline errno_t copyParameterKey_(wchar_t *dst, size_t dstSizeInWords, const wchar_t *line)
{ return isValidParameter(line) ? wcsncpy_s(dst, dstSizeInWords, getParameterKeyTop(line), getParameterKeyLen_(line)) : (errno_t)(dst[0] = L'\0'); }
inline errno_t copyParameterValue_(wchar_t *dst, size_t dstSizeInWords, const wchar_t *line)
{ return isValidParameter(line) ? wcsncpy_s(dst, dstSizeInWords, getParameterValueTop_(line), getParameterValueLen_(line)) : (errno_t)(dst[0] = L'\0'); }

// end new functions


inline size_t getSectionNameLen(const wchar_t *token) { return getSectionSentinel(token) - token - 1; }
inline size_t getParameterKeyNameLen(const wchar_t *token) { return getParameterKeySentinel(token) - token; }
inline size_t getParameterValueNameLen(const wchar_t *token) { return getLineSentinel(token) - getParameterValueTop(token); }

inline int isEmptyChar(wchar_t c) { static const wchar_t EMPTY_CHARS[] = {
    ' ',
    '\n',
    '\t',
    '\r'
}; int res = 0; for (int i = 0; i < _countof(EMPTY_CHARS); ++i) res |= EMPTY_CHARS[i] == c; return res; }
inline int isSection(const wchar_t *token) { return token[0] == '[' && getSectionSentinel(token) != NULL; }
inline int isParameter(const wchar_t *token) { return !isEmptyChar(token[0]) && token[0] != '=' && getParameterKeySentinel(token) != NULL; }
inline int existsParameterValue(const wchar_t *token) { return isParameter(token) && getLineSentinel(token) - getParameterValueTop(token) > 0; }
inline errno_t copySectionName(wchar_t *dst, size_t dstSizeInWords, const wchar_t *srcToken) { return wcsncpy_s(dst, dstSizeInWords, srcToken + 1, getSectionNameLen(srcToken)); }
inline errno_t copyKeyName(wchar_t *dst, size_t dstSizeInWords, const wchar_t *srcToken) { return wcsncpy_s(dst, dstSizeInWords, srcToken, getParameterKeyNameLen(srcToken)); }
inline errno_t copyValueName(wchar_t *dst, size_t dstSizeInWords, const wchar_t *srcToken) { return existsParameterValue(srcToken) ? wcsncpy_s(dst, dstSizeInWords, getParameterValueTop(srcToken), getParameterValueNameLen(srcToken)) : (errno_t)(dst[0] = L'\0'); }

inline int assertParameter(const wchar_t *token) { return getCommentTop(token) == NULL ? isParameter(token) : getParameterKeySentinel(token) < getCommentTop(token) ; }

#ifdef __cplusplus
}
#endif
