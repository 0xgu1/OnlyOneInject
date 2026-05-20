#pragma once
#include <Windows.h>
#include <stdio.h>

VOID PrintHexBytes(LPCSTR Name, PBYTE Data, SIZE_T size);
VOID GenerateRandomBytes(PBYTE pByte, SIZE_T sSize);
BOOL ReadRawFile(const char* FileInput, PDWORD sPayloadSize, unsigned char** pPayloadData);


