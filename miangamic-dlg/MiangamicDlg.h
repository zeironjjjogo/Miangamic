#pragma once

#include <Windows.h>

#ifdef DLGLIB_EXPORTS
#define DLG_API __declspec(dllexport)
#else
#define DLG_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*LPDLGCALLBACK)(int i);
typedef struct _DLGPARAMS {
	const wchar_t* title;
	const wchar_t** items;
	int n_items;
	int defaultPos;
	LPDLGCALLBACK callback;
} DLGPARAMS;

DLG_API INT_PTR ShowDlg(DLGPARAMS *params);

#ifdef __cplusplus
}
#endif
