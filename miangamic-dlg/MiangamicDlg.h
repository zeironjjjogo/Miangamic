#pragma once

#include "pch.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*LPDLGCALLBACK)(int i);
typedef struct _DLGPARAMS {
	HINSTANCE hInst;
	HWND hWndParent;
	const wchar_t* title;
	const wchar_t* comboTitle;
	const wchar_t** items;
	int n_items;
	int defaultPos;
	LPDLGCALLBACK callback;
} DLGPARAMS;

INT_PTR ShowDlg(DLGPARAMS *params);

#ifdef __cplusplus
}
#endif
