#include <Windows.h>
#include "IAT_BOOSTRAP_LOADER.H"
#include "IAT_STRING_STUFF.H"
#include "IAT_DLLS.H"

#include "DIAT.H"
extern int main(int argc, const char* argv[]);
extern void SETUP_PIPES();

// water mark for compile flags. defined in main.cpp
extern const char* WaterMarkString;


loaded_dlls IAT_IMPORT_DLL_LIST;
DIAT_LIST IAT_IMPORT_API_LIST;

#define DEBUG

// this should only be ever used for LWANSI init


/*
*     if (!getaddr || !kernel32)
        return;

    // --- core heap + conversion APIs (ANSI + Unicode) ---

    IAT_GetProcessHeap = (IAT_GetProcessHeapPtr)getaddr(kernel32, "GetProcessHeap");
    IAT_HeapAlloc = (IAT_HeapAllocPtr)getaddr(kernel32, "HeapAlloc");
    IAT_HeapReAlloc = (IAT_HeapReAllocPtr)getaddr(kernel32, "HeapReAlloc");
    IAT_HeapFree = (IAT_HeapFreePtr)getaddr(kernel32, "HeapFree");

    IAT_MultiByteToWideChar = (IAT_MultiByteToWideCharPtr)getaddr(kernel32, "MultiByteToWideChar");
    IAT_WideCharToMultiByte = (IAT_WideCharToMultiBytePtr)getaddr(kernel32, "WideCharToMultiByte"); 

    // --- ANSI string APIs ---

    IAT_lstrlenA = (IAT_lstrlenAPtr)getaddr(kernel32, "lstrlenA");
    IAT_lstrcpyA = (IAT_lstrcpyAPTR)getaddr(kernel32, "lstrcpyA");
    IAT_lstrcatA = (IAT_lstrcatAPtr)getaddr(kernel32, "lstrcatA");
    IAT_lstrcmpA = (IAT_lstrcmpAPTR)getaddr(kernel32, "lstrcmpA");
    IAT_lstrcmpiA = (IAT_lstrcmpiAPTR)getaddr(kernel32, "lstrcmpiA");

    // --- Unicode string APIs (optional) ---

    if (IncludeUnicode)
    {
        IAT_lstrlenW = (IAT_lstrlenWPtr)getaddr(kernel32, "lstrlenW");
        IAT_lstrcatW = (IAT_lstrcatWPtr)getaddr(kernel32, "lstrcatW");
        IAT_lstrcmpW = (IAT_lstrcmpWPTR)getaddr(kernel32, "lstrcmpW");
        IAT_lstrcmpiW = (IAT_lstrcmpiWPTR)getaddr(kernel32, "lstrcmpiW");
    }
*/


FARPROC WINAPI DIAT_GetProcAddress(HMODULE x, LPCSTR Target)
{
	if (IAT_IMPORT_API_LIST.xGetProcAddress == 0)
	{
		return GetProcAddress(x, Target);
	}
	else
	{
		HMODULE* sain =  (HMODULE*) & IAT_IMPORT_DLL_LIST;
		if ((*sain) == x)
		{

		}


	}
}

/// <summary>
/// Must Be called first
/// </summary>
/// <returns></returns>
BOOL BootStrapImportLoad()
{
	IAT_ZeroTables(&IAT_IMPORT_API_LIST, &IAT_IMPORT_DLL_LIST, FALSE);

	if (FAILED(IAT_LoadTable(&IAT_IMPORT_API_LIST, &IAT_IMPORT_DLL_LIST, 0, IATLT_LoadLibraryA)))
	{
		return FALSE;
	}

	if (FAILED(IAT_LoadTable(&IAT_IMPORT_API_LIST, &IAT_IMPORT_DLL_LIST, 0, IATLT_GetProcAddress)))
	{
		return FALSE;
	}


	// this is used the rest of the IAT_LoadLibrary mainly to go ok no hard coding paths.
	IAT_LoadTable(&IAT_IMPORT_API_LIST, &IAT_IMPORT_DLL_LIST, IATLT_GetSystemDirectoryW, IATLT_GetSystemDirectoryA);


	

	// hold up, the reason this is here is for canaray check for unicode support later
	// we liternally don't care if it fails or not. We check later
	IAT_LoadTable(&IAT_IMPORT_API_LIST, &IAT_IMPORT_DLL_LIST, IATLT_CommandLineToArgvW, 0);

	return TRUE;
}

DWORD LWAnsiStringTapeArray[] = { 22, 23, 24, 25, 26,27, 28, 29, 30, 31, 0};
BOOL BootStrapImportLWAnsiStringNeeds()
{

	if (FAILED(IAT_LoadTableViaTapeArray(&IAT_IMPORT_API_LIST, &IAT_IMPORT_DLL_LIST, 0, LWAnsiStringTapeArray)))
	{
		return false;
	}
	return true;
}
/// <summary>
/// This is a placeholder to have the system do it itself Ie the unicode version of GetCommandLineW -> CommandLineAsArgv; It's currently implewmented via goto unicode and back
/// </summary>
/// <param name="lpCmdLine">from GetCommandLineA()</param>
/// <param name="pArgc">pointer to place argc for main</param>
/// <returns>array of char* each allocated with LocalAlloc and the array itself was.</returns>
/// <remarks>This routine is NOT intended to be called outside of the SystemStart routine below. Why this way. Most main() is not gonna care how it gets the parsed stuff.  </remarks>
LPCSTR* CommandLineAsArgv(LPSTR lpCmdLine, int* pArgc)
{
	int size_needed = MultiByteToWideChar(CP_ACP, 0, lpCmdLine, -1, nullptr, 0);

	HGLOBAL UnicodeString = LocalAlloc(LMEM_ZEROINIT, size_needed * sizeof(char) * 2);
	if (UnicodeString == nullptr)
	{
		return nullptr;
	}
	else
	{
		/*
		* What we're doing here essential is using the Unicode Stuff to get to ANSI and present that to our main.
		* 
		* Eventually this will need to be gutted to be replaced with something that will *not* depend on unicode.
		* Win95 if we're gonna try supported it has no unicode support. We need to have a cli parser that doesn't depend on unicode.
		* and using the Unicode Version while debugging stuff and coding it is fine.
		* 
		* This part of the app essentially is planned to be the only unicode part until we drop it. The rest is ANSI and lets the os
		* determine what to code
		*/
		
		// covert our Command Line to a Unicode string for the shell32 call
		void* pUnicodeString = LocalLock(UnicodeString);
		int result = MultiByteToWideChar(CP_ACP, 0, lpCmdLine, -1, (LPWSTR)pUnicodeString, size_needed);

		auto res = CommandLineToArgvW((LPWSTR)pUnicodeString, pArgc);
		// clean up:: Note why no SEH?  We can't assume the os supports it. 
		LocalUnlock(UnicodeString);
		LocalFree(UnicodeString);
		pUnicodeString = nullptr;

		/*
		* What we're lazy doing is making an array with LocalAlloc of LPCSTR data.
		* 
		* Then allocating a LPCSTR for each entry we find in the unicode one, copying it as ansi to the target and moving on with our life.
		*/
		LPCSTR* Args = (LPCSTR*)LocalAlloc(LMEM_ZEROINIT, sizeof(LPCSTR) * (*pArgc));
		for (int i = 0; i < *pArgc; i++)
		{
			size_needed = WideCharToMultiByte(CP_ACP, 0, res[i], -1, nullptr, 0, nullptr, nullptr);
			HLOCAL ref = LocalAlloc(LMEM_ZEROINIT, size_needed);
			void* target=0;
			if (ref != 0)
			{
				target = LocalLock(ref);
				if (target == 0)
				{
					return nullptr;
				}

				WideCharToMultiByte(CP_ACP, 0, res[i], -1, (LPSTR)target, size_needed, nullptr, nullptr);
				Args[i] = (LPCSTR)target;
			}
			else
			{
				return nullptr;
			}

		}

		return Args;

	}

}




INT SystemStart()
{
	BOOL TriggerUnicodeStrings = false;


	if (!BootStrapImportLoad())
	{
		return INT_MIN;
	}
	else
	{
		if (IAT_IMPORT_API_LIST.xCommandLineToArgvW != 0)
		{
			TriggerUnicodeStrings = true;
		}
		else
		{
			TriggerUnicodeStrings = false;
		}
	}



#ifndef  LWANSISTRING_HARDIMPORTS
	// this code  configures the LWAnsiString subsystem.
	// the routine calls IAT_GetProcAddress (think GetProcAddress) in windows
	// and passes iatKernel32 tru a series of routiens.
	Midas_LWANSISTRING_Init(TriggerUnicodeStrings, IAT_GetProcAddress, iatKernel32,  &IAT_IMPORT_DLL_LIST , &IAT_IMPORT_API_LIST);
	
#endif // ! LWANSISTRING_HARDIMPORTS

	int argc = 0;
	auto CmdLine = GetCommandLineA();

	LPCSTR* Args = CommandLineAsArgv(CmdLine, &argc);
	int ret = main(argc, Args);
	for (int i = 0; i < argc; i++)
	{
		LocalFree((void*)Args[i]);
	}


	IAT_ZeroTables(&IAT_IMPORT_API_LIST, &IAT_IMPORT_DLL_LIST, TRUE);


	IAT_DynamicLink_BootStrapCleanup();
	LocalFree(Args);
	ExitProcess(ret);
}