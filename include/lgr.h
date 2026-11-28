#pragma once

#include <stdio.h>

typedef enum {
    LGR_DEBUG,
    LGR_INFO,
    LGR_WARNING,
    LGR_ERROR,
    LGR_CRITICAL
} LGR_LEVEL;

typedef void (*OTRG_FUNC)(const wchar_t *msg);

typedef struct {
    LGR_LEVEL level;
    OTRG_FUNC func;
} OTRG;

typedef struct {
    union u_states {
        LGR_LEVEL level;
        struct u_separated {
            unsigned int lev : sizeof(LGR_LEVEL) * 8 / 2;
            unsigned int : sizeof(LGR_LEVEL) * 8 / 2 - 1;
            unsigned int mode : 1;
        } separated;
    } flag;
    union u_target {
        FILE *fp;
        OTRG_FUNC func;
    } target;
} OTGT;

int SetTargetOutputStream(LGR_LEVEL level, FILE *fp);
int SetTargetOutputFuction(LGR_LEVEL level, OTRG_FUNC func);
void LogMsgTgts(LGR_LEVEL level, const wchar_t *file, int line, const wchar_t *func, const wchar_t *msg);
void LogMsgTgtsF(LGR_LEVEL level, const wchar_t *file, int line, const wchar_t *func, const wchar_t *fmt, ...);
void CloseTargetOutputStream();

#define LGRD(msg) LogMsgTgts(LGR_DEBUG, __FILEW__, __LINE__, __FUNCTIONW__, msg)
#define LGRI(msg) LogMsgTgts(LGR_INFO, __FILEW__, __LINE__, __FUNCTIONW__, msg)
#define LGRW(msg) LogMsgTgts(LGR_WARNING, __FILEW__, __LINE__, __FUNCTIONW__, msg)
#define LGRE(msg) LogMsgTgts(LGR_ERROR, __FILEW__, __LINE__, __FUNCTIONW__, msg)


#define LGREN(err_no) LogMsgTgts(LGR_ERROR, __FILEW__, __LINE__, __FUNCTIONW__, _wcserror(err_no))

#define LGRFD(msgfmt, ...) LogMsgTgtsF(LGR_DEBUG, __FILEW__, __LINE__, __FUNCTIONW__, msgfmt, __VA_ARGS__)
#define LGRFI(msgfmt, ...) LogMsgTgtsF(LGR_INFO, __FILEW__, __LINE__, __FUNCTIONW__, msgfmt, __VA_ARGS__)
#define LGRFW(msgfmt, ...) LogMsgTgtsF(LGR_WARNING, __FILEW__, __LINE__, __FUNCTIONW__, msgfmt, __VA_ARGS__)
#define LGRFE(msgfmt, ...) LogMsgTgtsF(LGR_ERROR, __FILEW__, __LINE__, __FUNCTIONW__, msgfmt, __VA_ARGS__)

int SetOutputTarget(OTRG trg);
int GetOutputTarget(int idx, OTRG *pTrg);

void LogMsg(LGR_LEVEL level, const wchar_t *file, int line, const wchar_t *func, const wchar_t *msg);
void LogMsgF(LGR_LEVEL level, const wchar_t *file, int line, const wchar_t *func, const wchar_t *fmt, ...);

#define LGR_LOG(level, msg) LogMsg(level, __FILEW__, __LINE__, __FUNCTIONW__, msg)
#define LGR_LOGF(level, fmt, ...) LogMsgF(level, __FILEW__, __LINE__, __FUNCTIONW__, fmt, __VA_ARGS__)

void InitLGR(const char *logFilePath);
void UninitLGR();
