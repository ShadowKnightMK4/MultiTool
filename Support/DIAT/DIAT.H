#pragma once
#ifndef __DIAT_H____MIDAS
#define __DIAT_H____MIDAS
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
extern "C" {

	typedef HRESULT (WINAPI* SHEmptyRecycleBinAPtr)(
		HWND   hwnd,
		LPCSTR pszRootPath,
		DWORD  dwFlags
		);

	typedef HRESULT(WINAPI* SHEmptyRecycleBinWPtr)(
		HWND   hwnd,
		LPCWSTR pszRootPath,
		DWORD  dwFlags
		);


	typedef int (WINAPI* GetVersionInfoExAPtr)(
		LPOSVERSIONINFOEXA lpVersionInformation
		);

	typedef int (WINAPI* GetVersionInfoExWPtr)(
		LPOSVERSIONINFOEXW lpVersionInformation
		);


	typedef HANDLE(WINAPI* GetStdHandlePtr)(
		DWORD nStdHandle
		);

	typedef LONG( WINAPI* RtlGetVersionPtr)(LPOSVERSIONINFOEXW x);


	typedef HMODULE(WINAPI* LoadLibraryAPtr)(LPCSTR);
	typedef FARPROC(WINAPI* GetProcAddressPtr)(HMODULE, LPCSTR);


	typedef HANDLE(WINAPI* OpenProcessPtr)(
		DWORD dwDesiredAccess,
		BOOL bInheritHandle,
		DWORD dwProcessId
		);

	typedef VOID(WINAPI* SetLastErrorPtr)(
		DWORD dwErrCode
		);

	typedef BOOL(WINAPI* CloseHandlePtr)(
		HANDLE hObject
		);

	typedef DWORD(WINAPI* GetLastErrorPtr)();

	typedef DWORD(WINAPI* WaitForSingleObjectPtr)(
		HANDLE hHandle,
		DWORD dwMilliseconds
		);

	typedef int (WINAPI* lstrcmpiAPtr)(
		LPCSTR lpString1,
		LPCSTR lpString2
		);

	typedef HLOCAL(WINAPI* LocalAllocPtr)(
		UINT uFlags,
		SIZE_T uBytes
		);

	typedef HLOCAL(WINAPI* LocalFreePtr)(
		HLOCAL hMem
		);

	typedef LONG (NTAPI* NtTerminateProcessPtr)(
		HANDLE ProcessHandle,
		LONG ExitStatus
		);

	typedef BOOL(WINAPI* TerminateProcessPtr)(
		HANDLE hProcess,
		UINT uExitCode
		);

	typedef BOOL(WINAPI* FreeLibraryPtr)(
		HMODULE hLibModule
		);

	typedef LPWSTR* (WINAPI* CommandLineToArgvWPtr)(
		LPCWSTR lpCmdLine,
		int* pNumArgs
		);


	typedef LPVOID(WINAPI* LocalLockPtr)(
		HLOCAL hMem
		);

	typedef HLOCAL(WINAPI* LocalFreePtr)(
		HLOCAL hMem
		);

	typedef BOOL(WINAPI* LocalUnlockPtr)(
		HLOCAL hMem
		);

	typedef int (WINAPI* MultiByteToWideCharPtr)(
		UINT CodePage,
		DWORD dwFlags,
		LPCCH lpMultiByteStr,
		int cbMultiByte,
		LPWSTR lpWideCharStr,
		int cchWideChar
		);

	typedef int (WINAPI* WideCharToMultiBytePtr)(
		UINT CodePage,
		DWORD dwFlags,
		LPCWCH lpWideCharStr,
		int cchWideChar,
		LPSTR lpMultiByteStr,
		int cbMultiByte,
		LPCCH lpDefaultChar,
		LPBOOL lpUsedDefaultChar
		);

	typedef int (WINAPI* lstrcmpAPtr)(
		LPCSTR lpString1,
		LPCSTR lpString2
		);

	typedef LPVOID(WINAPI* HeapReAllocPtr)(
		HANDLE hHeap,
		DWORD dwFlags,
		LPVOID lpMem,
		SIZE_T dwBytes
		);

	typedef LPSTR(WINAPI* lstrcatAPtr)(
		LPSTR lpString1,
		LPCSTR lpString2
		);

	typedef int (WINAPI* lstrcmpiWPtr)(
		LPCWSTR lpString1,
		LPCWSTR lpString2
		);

	typedef LPWSTR(WINAPI* lstrcatWPtr)(
		LPWSTR lpString1,
		LPCWSTR lpString2
		);

	typedef int (WINAPI* lstrcmpWPtr)(
		LPCWSTR lpString1,
		LPCWSTR lpString2
		);

	typedef LPSTR(WINAPI* lstrcpPtr)(
		LPSTR lpString1,
		LPCSTR lpString2
		);

	typedef LPWSTR(WINAPI* lstrcpyWPtr)(
		LPWSTR lpString1,
		LPCWSTR lpString2
		);

	typedef LPWSTR(WINAPI* lstrcpyAPtr)(
		LPSTR lpString1,
		LPCSTR lpString2
		);


	typedef UINT(WINAPI* GetSystemDirectoryAPtr)(
		LPSTR lpBuffer,
		  UINT  uSize
	);

	typedef UINT(WINAPI* GetSystemDirectoryWPtr)(
		 LPWSTR lpBuffer,
		 UINT  uSize
		);

typedef HANDLE (WINAPI* GetProcessHeapPtr)();


	// indicates which entry in loaded_dll that zero does *not* free
	#define SPECIAL_CASE_KERNEL32 (1)
	/// <summary>
	/// struct of all dlls loaded by our support library
	/// </summary>
	typedef struct loaded_dlls
	{
		HMODULE SHELL32;
		HMODULE KERNEL32;
		HMODULE USER32;
		HMODULE SEC32;
		HMODULE NTDLL;
	};

	typedef struct DIAT_LIST
	{
		SHEmptyRecycleBinAPtr xSHEmptyRecycleBinA;
		SHEmptyRecycleBinWPtr xSHEmptyRecycleBinW;
		GetVersionInfoExAPtr xGetVersionExA;
		GetVersionInfoExWPtr xGetVersionExW;
		RtlGetVersionPtr xRtlGetVersion;
		OpenProcessPtr xOpenProcess;
		SetLastErrorPtr xSetLastError;
		WaitForSingleObjectPtr xWaitForSingleObject;
		CloseHandlePtr xCloseHandle;
		GetLastErrorPtr xGetLastError;
		lstrcmpiAPtr xlstrcmpiA;
		LocalAllocPtr xLocalAlloc;
		LocalFreePtr xLocalFree;
		NtTerminateProcessPtr xNtTerminateProcess;
		TerminateProcessPtr xTerminateProcess;
		FreeLibraryPtr xFreeLibrary;
		LoadLibraryAPtr xLoadLibraryA;
		GetProcAddressPtr xGetProcAddress;
		CommandLineToArgvWPtr xCommandLineToArgvW;
		LocalLockPtr xLocalLock;
		LocalUnlockPtr xLocalUnlock;
		MultiByteToWideCharPtr xMultiByteToWideChar;
		WideCharToMultiBytePtr xWideCharToMultiByte;
		lstrcmpAPtr xlstrcmpA;
		HeapReAllocPtr xHeapReAlloc;
		lstrcatAPtr xlstrcatA;
		lstrcmpiWPtr xlstrcmpiW;
		lstrcatWPtr xlstrcatW;
		lstrcmpWPtr xlstrcmpW;
		lstrcpyAPtr xlstrcpyA;
		lstrcpyWPtr xlstrcpyW;
		GetSystemDirectoryAPtr xGetSystemDirectoryA;
		GetSystemDirectoryWPtr xGetSystemDirectoryW;
		GetProcAddressPtr xGetProcessHeap;
		GetStdHandlePtr xGetStdHandle;
	} DIAT_LIST;


#define IATLT_SHELLEMPTYBIN_A 1
#define IATLT_SHELLEMPTYBIN_W 2
#define IATLT_GetVersionExA 3
#define IATLT_GetVersionExW 4
#define IATLT_RtlGetVersion 5
#define IATLT_OpenProcess 6
#define IATLT_SetLastError 7
#define IATLT_WaitForSingleObject 8
#define IATLT_CloseHandle 9
#define IATLT_GetLastError 10
#define IATLT_lstrcmpiA 11
#define IATLT_LocalAlloc 12
#define IATLT_LocalFree 13
#define IATLT_NtTerminateProcess 14
#define IATLT_TerminateProcess 15
#define IATLT_FreeLibrary 16
#define IATLT_LoadLibraryA 17
#define IATLT_GetProcAddress 18
#define IATLT_CommandLineToArgvW 19
#define IATLT_LocalLock 20
#define IATLT_LocalUnlock 21
#define IATLT_MultiByteToWideChar 22
#define IATLT_WideCharToMultiByte 23
#define IATLT_lstrcmpA 24
#define IATLT_HeapReAlloc 25
#define IATLT_lstrcatA 26
#define IATLT_lstrcmpiW 27
#define IATLT_lstrcatW 28
#define IATLT_lstrcmpW 29
#define IATLT_lstrcpyA 30
#define IATLT_lstrcpyW 31
#define IATLT_GetSystemDirectoryA 32
#define IATLT_GetSystemDirectoryW 33
#define IATLT_GetProcessHeap 34
#define IATLT_lstrlenA 35
#define IATLT_HeapAlloc 36
#define IATLT_HeapFree 37
#define IATLT_lstrlenW 38
#define IATLT_lstrcmpiA 39
#define IATLT_GetStdHandle 40

#define IATLT_ISVALID(x) (  ((x) != 0)) && ((x >= 1) && (x <= 34))


	
	/// <summary>
	/// Load one of the import swe know
	/// </summary>
	/// <param name="IAT">see DIATLIST</param>
	/// <param name="Please">dword index of what to load, not a failure if not foudn</param>
	/// <param name="Required">dword index of what to load, is failure if not found</param>
	/// <returns></returns>
	HRESULT IAT_LoadTable(DIAT_LIST* IAT, loaded_dlls* dll_handles, DWORD Please, DWORD Required);


	/// <summary>
	/// Run thru a tape struct (array of DWORDS) { IMPORTANT! Ensure your dwords are sorted ascending (1,3,5,8,10, whatever) and end with 0 or this code breaks
	/// </summary>
	/// <param name="IAT"></param>
	/// <param name="dll_handles"></param>
	/// <param name="Please"></param>
	/// <param name="Required"></param>
	/// <returns></returns>
	HRESULT IAT_LoadTableViaTapeArray(DIAT_LIST* IAT, loaded_dlls* dll_handles, DWORD* Please, DWORD* Required);

	/// <summary>
	/// Initialize the data structures for start and optionally freet the dlls 
	/// </summary>
	/// <param name="IAT"></param>
	/// <param name="handles"></param>
	/// <param name="FreeData">if true, calls FreeLibrary (IF IT DOES LOADED HERE!) on each dll</param>
	void IAT_ZeroTables(DIAT_LIST* IAT, loaded_dlls* handles, BOOL FreeData);

}

#endif

