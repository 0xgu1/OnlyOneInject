#pragma once
#include <Windows.h>

BOOL EnumerateProcess(LPCSTR ProcName, DWORD* pPID, HANDLE* hPROCESS);
BOOL Inject(HANDLE* hProcess, unsigned char* pPayload, SIZE_T sPayload);
BOOL ThreadHijacking(IN PBYTE Shellcode, IN SIZE_T sShellcode, HANDLE* hThread);
VOID FunctionSacrificie();
