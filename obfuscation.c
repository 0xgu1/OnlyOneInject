#include "obfuscation.h"

typedef struct {

	DWORD Length;

	DWORD MaximumLength;

	PVOID Buffer;

}USTRING;

typedef NTSTATUS(NTAPI* fnSystemFunction032)(
	USTRING* Data,
	USTRING* Key
	);





BOOL Xor_Encrypted(IN PBYTE shellcode, IN SIZE_T sizeShellcode, IN BYTE key) {

	for (size_t i = 0; i < sizeShellcode; i++) {
		shellcode[i] = shellcode[i] ^ (key + i);
	}
	
	return TRUE;
}


BOOL Rc4Function(IN PBYTE KEY, IN PBYTE pPayload, IN DWORD SizeKey, IN DWORD sPayload) {

	NTSTATUS STATUS = NULL;
	

	USTRING key = { .Buffer = KEY, .Length = SizeKey, .MaximumLength = SizeKey },
	Data = {.Buffer = pPayload, .Length = sPayload, .MaximumLength = sPayload};

	fnSystemFunction032 pSystemFunction032 = (fnSystemFunction032)GetProcAddress(LoadLibraryA("Advapi32"),"SystemFunction032");

	if ((STATUS = pSystemFunction032(&Data, &key)) != 0x0) {
		printf("Error");
		return FALSE;
	}

	return TRUE;
}





