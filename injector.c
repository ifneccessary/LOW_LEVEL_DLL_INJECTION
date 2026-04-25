#pragma once
#pragma comment (lib,"ntdll")
#include <stdio.h>
#include <windows.h>
#include "injector.h"

int main(int argc, char* argv[]){

if(argc<3)
	return EXIT_FAILURE;
const char* DLL_PATH=argv[1];
SIZE_T COMMITED_BYTES;
const DOWRD PID=atoi(argv[2]);

HANDLE Hproc=OpenProcess(PROCESS_ALL_ACCESS,NULL,PID);

HMODULE hNtdll=GetModuleHandleA("ntdll");
HMODULE hKernel32= GetModuleHandleA("kernel32");

pNTCreateThreadEx NT_CR_THREAD_EX=(pNTCreateThreadEx)GetProcAddress(hNtdll,"NtCreateThreadEx");
PTHREAD_START_ROUTINE HLoadLibrary = (PTHREAD_START_ROUTINE)GetProcAddress(hKernel32,"LoadLibrary");

void* ARG_ADDR=VirtualAllocEx(Hproc,NULL,sizeof(DLL_PATH),MEM_RESERVE | MEM_COMMIT,PAGE_EXECUTE_READWRITE);
WriteProcessMemory(Hproc,ARG_ADDR,DLL_PATH,sizeof(DLL_PATH),&COMMITED_BYTES);
HANDLE THandle;
OBJECT_ATTRIBUTES OBJ_ATTR;
NTSTATUS status=NT_CR_THREAD_EX(&THandle,THREAD_ALL_ACCESS,&OBJ_ATTR,Hproc,HLoadLibrary,ARG_ADDR,FALSE,NULL,NULL,NULL,NULL);

CLEANUP:
 if(Thandle)
	 CloseHandle(Thandle);
 if(Hproc)
	 CloseHandle(Hproc);

return EXIT_SUCCESS;
}
