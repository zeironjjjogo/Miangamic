#pragma once
#include "inistructures.h"

#ifdef __cplusplus
extern "C" {
#endif

// "fp" must be opened with "ccs=UTF-8"
int INIWrite(FILE *fp, const CONFIGURE *pConfig);

#ifdef __cplusplus
}
#endif
