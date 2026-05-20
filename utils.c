#include "utils.h"

VOID PrintHexBytes(LPCSTR Name, PBYTE Data, SIZE_T size) {

	printf("Unsigned char %s[] = {", Name);
	for (int i = 0; i < size; i++) {
		if (i % 16 == 0) {
			printf("\n\t");
		}

		if (i < size - 1) {
			printf("0x%0.2X, ", Data[i]);
		}
		else {
			printf("0x%0.2X ", Data[i]);
		}

	}
	printf("};\n\n\n");
}




VOID GenerateRandomBytes(PBYTE pByte, SIZE_T sSize) {

	for (int i = 0; i < sSize; i++) {
		pByte[i] = (BYTE)rand() % 0xFF;
	}
}


BOOL ReadRawFile(const char* FileInput, PDWORD sPayloadSize, unsigned char** pPayloadData) {

	HANDLE hFile = NULL;
	DWORD FileSize = 0;
	DWORD lpNumberOfBytes = 0;

	// Open File .bin 
	hFile = CreateFileA(FileInput, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		printf("Error CreateFileA: %d \n", GetLastError());
		return FALSE;
	}

	// Get size of file
	FileSize = GetFileSize(hFile, NULL);

	// Allocate Memory for Payload before read file.
	unsigned char* Payload = (unsigned char*)HeapAlloc(GetProcessHeap(), 0, FileSize);
	ZeroMemory(Payload, FileSize);

	// Read File
	if (!ReadFile(hFile, Payload, FileSize, &lpNumberOfBytes, NULL)){
		printf("Error Read File: %d \n", GetLastError());
		return FALSE;
	}

	// Saved id
	*pPayloadData = Payload;
	*sPayloadSize = lpNumberOfBytes;
	CloseHandle(hFile);

	// Check
	if (*pPayloadData == NULL || *sPayloadSize == NULL)
		return FALSE;
	
	return TRUE;
}
