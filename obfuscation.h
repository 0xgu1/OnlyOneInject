#pragma once
#include <Windows.h>
#include <stdio.h>

BOOL Xor_Encrypted(IN PBYTE shellcode, IN SIZE_T sizeShellcode, IN PBYTE key);
BOOL Rc4Function(IN PBYTE KEY, IN PBYTE pPayload, IN DWORD SizeKey, IN DWORD sPayload);

