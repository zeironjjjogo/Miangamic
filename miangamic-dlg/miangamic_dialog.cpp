// miangamic_dialog.cpp : スタティック ライブラリ用の関数を定義します。
//

#include "MiangamicDlg.h"

extern "C" LPDLGCALLBACK callbackFunc = NULL;

INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_INITDIALOG: {
		// ダイアログの初期化処理をここに追加します
		HWND hWndParent = GetParent(hwndDlg);
		RECT rcDlg, rcParent;
		if (hWndParent) {
			GetWindowRect(hWndParent, &rcParent);
			GetWindowRect(hwndDlg, &rcDlg);
			int x = rcParent.left + (rcParent.right - rcParent.left - (rcDlg.right - rcDlg.left)) / 2;
			int y = rcParent.top + (rcParent.bottom - rcParent.top - (rcDlg.bottom - rcDlg.top)) / 2;
			SetWindowPos(hwndDlg, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
		}
		else {
			// 親ウィンドウがない場合は、画面の中央に配置する
			int screenWidth = GetSystemMetrics(SM_CXSCREEN);
			int screenHeight = GetSystemMetrics(SM_CYSCREEN);
			GetWindowRect(hwndDlg, &rcDlg);
			int x = (screenWidth - (rcDlg.right - rcDlg.left)) / 2;
			int y = (screenHeight - (rcDlg.bottom - rcDlg.top)) / 2;
			SetWindowPos(hwndDlg, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
		}
		DLGPARAMS* params = (DLGPARAMS*)lParam;
		callbackFunc = params->callback;
		if (params->items && params->n_items > 0) {
			SetWindowTextW(hwndDlg, params->title);

			HWND hStatic = GetDlgItem(hwndDlg, IDC_STATIC);
			SetWindowTextW(hStatic, params->comboTitle);

			HWND hCombo = GetDlgItem(hwndDlg, IDC_COMBO1);
			for (int i = 0; i < params->n_items; ++i) {
				ComboBox_AddString(hCombo, params->items[i]);
			}

			if (params->defaultPos != -1 && params->defaultPos < params->n_items) {
				ComboBox_SetCurSel(hCombo, params->defaultPos);
			}
		}
		return TRUE;
	}
	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDOK: {
			HWND hCombo = GetDlgItem(hwndDlg, IDC_COMBO1);
			int i = ComboBox_GetCurSel(hCombo);
			if (callbackFunc) {
				callbackFunc(i);
			}
		}
		[[fallthrough]];
		case IDCANCEL: {

			EndDialog(hwndDlg, LOWORD(wParam));
			return TRUE;
		}
		}
		break;
	}
	return FALSE;
}

extern "C" INT_PTR ShowDlg(DLGPARAMS *params)
{
	return DialogBoxParamW(params->hInst, MAKEINTRESOURCEW(IDD_DIALOG1), params->hWndParent, DialogProc, (LPARAM)params);
}
