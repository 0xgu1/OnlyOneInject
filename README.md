# OnlyOneInject

> Educational malware development tool for research and learning purposes only.

---

## ⚠️ Disclaimer

This project is intended **strictly for educational and research purposes**. Use only in controlled lab environments with explicit authorization. The author is not responsible for any misuse or damage caused by this tool. Do not use against systems you do not own or have permission to test.

---

## Description

OnlyOneInject is a shellcode payload tool built in C using the Windows API. It allows researchers to study common offensive techniques including shellcode encryption, process injection, and thread hijacking in a hands-on way.

---

## Features

### Encryption / Obfuscation
- **XOR Encryption** — single-byte rolling key (`key + i` per byte)
- **RC4 Encryption** — via `SystemFunction032` from `advapi32.dll` (native Windows RC4)

### Injection Techniques
- **Remote Process Injection** — injects shellcode into a remote process using `VirtualAllocEx`, `WriteProcessMemory`, `VirtualProtectEx`, and `CreateRemoteThread`
- **Local Thread Hijacking** — creates a sacrificial suspended thread, modifies the `RIP` register via `GetThreadContext` / `SetThreadContext`, and resumes execution

### Process Enumeration
- Enumerates running processes using `NtQuerySystemInformation` from `NTDLL.DLL` directly (no `CreateToolhelp32Snapshot`)

---

## Project Structure

```
OnlyOneInject/
├── OnlyOneInject.c     # Main entry point and CLI interface
├── inject.c            # Process injection, thread hijacking, process enumeration
├── inject.h
├── obfuscation.c       # XOR and RC4 encryption functions
├── obfuscation.h
├── utils.c             # Helper functions (hex print, random bytes, file read)
├── utils.h
├── OnlyOneInject.sln
└── OnlyOneInject.vcxproj
```

---

## Requirements

- Windows 10/11 x64
- Visual Studio 2019 or later with **Desktop development with C++** workload

---

## Building

1. Clone the repository
```bash
git clone https://github.com/0xgu1/OnlyOneInject.git
```

2. Open `OnlyOneInject.sln` in Visual Studio

3. Set configuration to `Debug` / `x64`

4. Build with `Ctrl + Shift + B`

---

## Usage

Run the compiled binary from a terminal:

```
========================================================
        [*] Welcome to OnlyOne Malware Tool [*]
========================================================
        You Have several options to choose
[1] Encrypted Shellcode in XOR, RC4, UUID
[2] Process Injection
[3] Thread Hijacking Local Thread Creation
```

### Option 1 — Encrypt Shellcode
- Provide a raw `.bin` shellcode file
- Choose XOR or RC4 encryption
- The tool generates the key and prints the encrypted shellcode as a hex array

### Option 2 — Process Injection
- Enter a target process name (e.g. `notepad.exe`)
- Provide a raw `.bin` shellcode file
- Choose encryption method
- The tool finds the process, encrypts, then injects and executes the shellcode

### Option 3 — Thread Hijacking
- Provide a raw `.bin` shellcode file
- Choose encryption method
- The tool creates a sacrificial suspended thread, hijacks its `RIP` register, and executes the payload

---

## Generating a test payload

```bash
msfvenom -p windows/x64/exec CMD=calc.exe -f raw -o test.bin
```

---

## References

- [VirtualAllocEx - MSDN](https://learn.microsoft.com/en-us/windows/win32/api/memoryapi/nf-memoryapi-virtualallocex)
- [GetThreadContext - MSDN](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getthreadcontext)
- [NtQuerySystemInformation - MSDN](https://learn.microsoft.com/en-us/windows/win32/api/winternl/nf-winternl-ntquerysysteminformation)
- [Maldev Academy](https://maldevacademy.com)

---

## Author

**0xgu1** — learning malware development for defensive and research purposes.
