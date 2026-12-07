



#define WIN32_LEAN_AND_MEAN
#include <stddef.h>
#include <Windows.h>
#include "DIAT.H"


extern "C" {

	const char data_shell32[] = "shell32.dll";
	const char data_kernel32[] = "kernel32.dll";
	const char data_user32[] = "user32.dll";
	const char dat_sec32[] = "LOOKIT UP.DLL";
	const char ntdll[] = "ntdll.dll";



	typedef struct entry
	{
		const char* dll;
		const char* entry;
	};

	typedef struct offbound
	{
		/// <summary>
		/// The flag in the Please and requred of IAT_LoadTable
		/// </summary>
		DWORD flag;
		/// <summary>
		/// THe index into our IAT_LIST below that describes what to load
		/// </summary>
		DWORD forward;
		/// <summary>
		/// THe offer into the DIAT_LIST that holds the location of the pointer
		/// </summary>
		unsigned long long PlaceHere;
		/// <summary>
		/// the offet into the loaded_dlls to place 
		/// </summary>
		unsigned long long DllStuctPlace;
	};


#define IAT_SPECIAL_CASE_LOADLIB (16)
#define IAT_SPECIAL_CASE_GETPROC (17)
	const char* IAT_LIST[][2] =
	{
		{data_shell32, "SHEmptyRecycleBinA"},
		{data_shell32, "SHEmptyRecycleBinW"},
		{data_kernel32, "GetVersionExA"},
		{data_kernel32, "GetVersionExW"},
		{ntdll, "RtlGetVersion"},
		{data_kernel32, "OpenProcess"},
		{data_kernel32, "SetLastError"},
		{data_kernel32, "WaitForSingleObject"},
		{data_kernel32, "GetLastError"},
		{data_kernel32, "CloseHandle"}	,
		{data_kernel32, "GetLastError" },
		{data_kernel32, "_lstrcmpiA"},
		{data_kernel32, "LocalAlloc"},
		{data_kernel32, "LocalFree"},
		{ntdll, "NtTerminateProcess"},
		{data_kernel32, "TerminateProcess"},
		{data_kernel32, "LoadLibraryA"},
		{data_kernel32, "GetProcAddress"},
		{data_shell32, "CommandLineToArgvW"},
		{data_kernel32, "LocalLock"},
		{data_kernel32, "LocalUnlock"},
		{data_kernel32, "MultiByteToWideChar"},
		{data_kernel32, "WideCharToMultiByte"},
		{data_kernel32, "lstrcmpA"},
		{data_kernel32, "HeapReAlloc"},
		{data_kernel32, "lstrcatA"},
		{data_kernel32, "lstrcmpiW"},
		{data_kernel32, "lstrcatW"},
		{data_kernel32, "lstrcmpW"},
		{data_kernel32, "lstrcpyA"},
		{data_kernel32, "lstrcpyW"},
		{data_kernel32, "GetSystemDirectoryA"},
		{data_kernel32, "GetSystemDirectoryW"},
		{data_kernel32, "GetProcessHeap"},
		{data_kernel32, "GetStdHandle"}
	};




	const offbound IAT_OFFER[] =
	{
		{IATLT_SHELLEMPTYBIN_A, 0, offsetof(DIAT_LIST, xSHEmptyRecycleBinA), offsetof(loaded_dlls,SHELL32)},
		{IATLT_SHELLEMPTYBIN_W, 1, offsetof(DIAT_LIST, xSHEmptyRecycleBinW),offsetof(loaded_dlls,SHELL32)},
		{IATLT_GetVersionExA, 2, offsetof(DIAT_LIST, xGetVersionExA), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_GetVersionExW, 3, offsetof(DIAT_LIST, xGetVersionExW), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_RtlGetVersion, 4, offsetof(DIAT_LIST, xRtlGetVersion), offsetof(loaded_dlls, NTDLL) },
		{ IATLT_OpenProcess, 5,  offsetof(DIAT_LIST, xOpenProcess), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_SetLastError, 6,  offsetof(DIAT_LIST, xSetLastError), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_WaitForSingleObject, 7, offsetof(DIAT_LIST, xWaitForSingleObject), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_GetLastError, 8, offsetof(DIAT_LIST, xGetLastError), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_CloseHandle, 9, offsetof(DIAT_LIST, xCloseHandle), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_GetLastError, 10, offsetof(DIAT_LIST, xGetLastError), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_lstrcmpiA, 11, offsetof(DIAT_LIST, xlstrcmpiA), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_LocalAlloc, 12, offsetof(DIAT_LIST, xLocalAlloc), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_LocalFree, 13, offsetof(DIAT_LIST, xLocalFree), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_NtTerminateProcess, 14, offsetof(DIAT_LIST, xNtTerminateProcess), offsetof(loaded_dlls, NTDLL)},
		{ IATLT_TerminateProcess, 15, offsetof(DIAT_LIST, xTerminateProcess), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_LoadLibraryA, 16, offsetof(DIAT_LIST, xLoadLibraryA), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_GetProcAddress, 17, offsetof(DIAT_LIST, xGetProcAddress), offsetof(loaded_dlls, KERNEL32)},
		{ IATLT_CommandLineToArgvW, 18, offsetof(DIAT_LIST, xCommandLineToArgvW), offsetof(loaded_dlls, SHELL32)},
		{ IATLT_LocalLock, 19, offsetof(DIAT_LIST, xLocalLock), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_LocalUnlock, 20, offsetof(DIAT_LIST, xLocalUnlock), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_MultiByteToWideChar, 21, offsetof(DIAT_LIST, xMultiByteToWideChar), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_WideCharToMultiByte, 22, offsetof(DIAT_LIST, xWideCharToMultiByte), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_lstrcmpA, 23, offsetof(DIAT_LIST, xlstrcmpA), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_HeapReAlloc, 24, offsetof(DIAT_LIST, xHeapReAlloc), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_lstrcatA, 25, offsetof(DIAT_LIST, xlstrcatA), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_lstrcmpiW, 26, offsetof(DIAT_LIST, xlstrcmpiW), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_lstrcatW, 27, offsetof(DIAT_LIST, xlstrcatW), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_lstrcmpW, 28, offsetof(DIAT_LIST, xlstrcmpW), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_lstrcpyA, 29, offsetof(DIAT_LIST, xlstrcpyA), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_lstrcpyW, 30, offsetof(DIAT_LIST, xlstrcpyW), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_GetSystemDirectoryA, 31, offsetof(DIAT_LIST, xlstrcpyW), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_GetSystemDirectoryW, 32, offsetof(DIAT_LIST, xlstrcpyW), offsetof(loaded_dlls, KERNEL32) },
		{ IATLT_GetProcessHeap, 33,  offsetof(DIAT_LIST, xGetProcessHeap), offsetof(loaded_dlls, KERNEL32) }, 
		{ IATLT_GetStdHandle, 34,  offsetof(DIAT_LIST, xGetStdHandle), offsetof(loaded_dlls, KERNEL32) },
		{0, 0, 0,0}
	};

	__inline bool ResolveEntry(const char* dllname, const char* routine_name, loaded_dlls* active_list, DIAT_LIST* PowerInput, unsigned long long offset_to_dll, unsigned long long offet_to_funcptr, LoadLibraryAPtr Loader, GetProcAddressPtr GetProc)
	{
		if (Loader == 0)
		{
			Loader = LoadLibraryA;
		}
		if (GetProc == 0)
		{
			GetProc = GetProcAddress;
		}

		HMODULE* TargetDLL = (HMODULE*) ((unsigned char*)active_list + offset_to_dll);
		FARPROC* TargetFunctionPtr = (FARPROC*)((unsigned char*)PowerInput + offet_to_funcptr);

		if ((*TargetDLL) == 0)
		{
			*TargetDLL = Loader(dllname);
		}

		if ((*TargetDLL) == 0)
		{
			return false;
		}
		else
		{
			*TargetFunctionPtr = GetProc(*TargetDLL, routine_name);
			if (*TargetFunctionPtr == 0)
			{
				return false;
			}
		}
		return true;

#ifndef UNIT_TEST_MODE

#endif
	}
	/// <summary>
	/// returns true if *all* members found, false if not
	/// </summary>
	/// <param name="WhichOnes"></param>
	/// <param name="x"></param>
	/// <returns></returns>
	/// <remarks>this routine assumes in the passed data stuff (x,/loads) is not null, the thing was already loaded and *skips* trying to load it again</remarks>
	bool IAT_Resolve(DWORD* WhichOnes, DIAT_LIST*x, loaded_dlls* loads )
	{
		bool resolved_all = true;
		bool cu = false;
		if (!IATLT_ISVALID(WhichOnes[0]))
		{
			return false;
		}
		for (int i = 0; ; i++)
		{
			if (IAT_OFFER[i].flag == 0)
			{
				break;
			}


			//if (((((WhichOnes & (IAT_OFFER[i].flag)) == (IAT_OFFER[i].flag)))))
			if (WhichOnes[0] == IAT_OFFER[i].flag)
			{
				GetProcAddressPtr GetProc;
				LoadLibraryAPtr LoadLib;
				entry y;
				y.dll = IAT_LIST[IAT_OFFER[i].forward][0];
				y.entry = IAT_LIST[IAT_OFFER[i].forward][1];


				if (x->xLoadLibraryA == 0)
				{
					LoadLib = LoadLibraryA;
				}
				else
				{
					LoadLib = x->xLoadLibraryA;
				}

				if (x->xGetProcAddress == 0)
				{
					GetProc = GetProcAddress;
				}
				else
				{
					GetProc = x->xGetProcAddress;
				}

				cu = ResolveEntry(IAT_LIST[IAT_OFFER[i].forward][0], IAT_LIST[IAT_OFFER[i].forward][1], loads,x, IAT_OFFER[i].DllStuctPlace, IAT_OFFER[i].PlaceHere, LoadLib, GetProc);
				if (!cu)
				{
					resolved_all = false;
				}
				break;
			}
			
			if (WhichOnes[0] != 0)
			{
				WhichOnes++;
			}
			if (WhichOnes[0] == 0)
				break;
		}
		return resolved_all;
	}

	BOOL CalledOK = false;
	

	void IAT_ZeroTables(DIAT_LIST* IAT, loaded_dlls* handles, BOOL FreeData)
	{
		FreeLibraryPtr FreeMe = nullptr;
		if (IAT != 0)
		{
			if (FreeData)
			{
				if (IAT->xFreeLibrary != 0)
				{
					FreeMe = IAT->xFreeLibrary;
				}
			}
			volatile unsigned char* tmp = (volatile unsigned char*)IAT;
			for (int i = 0; i < sizeof(DIAT_LIST); i++)
			{
				tmp[i] = (unsigned char)0;
			}
		}


		if (handles != 0)
		{
			/* notice we are techically freeing kernel32*/
			if (FreeData)
			{
				if (FreeMe != nullptr)
				{
					volatile HMODULE* step = (volatile HMODULE*)handles;
					for (int i = 0; i < (sizeof(loaded_dlls) / sizeof(HMODULE)); i++)
					
					{
						if (i == SPECIAL_CASE_KERNEL32) 
						{
							step[i] = (HMODULE)0;
							continue; 
						}
						FreeMe(step[i]);
						step[i] = (HMODULE)0;

					}
				}
			}
			else
			{
				HMODULE* step = (HMODULE*)handles;
				for (int i = 0; i < (sizeof(loaded_dlls) / sizeof(HMODULE)); i++)
				{
					step[i] = (HMODULE)0;
				}
			}
		}
	}

	HRESULT IAT_LoadTableViaTapeArray(DIAT_LIST* IAT, loaded_dlls* dll_handles, DWORD* Please, DWORD* Required)
	{

		HRESULT ret = S_OK;
		HRESULT please = S_OK;
		HRESULT req = S_OK;
		if (Please != 0)
		{
			if (!IAT_Resolve(Please, IAT, dll_handles))
			{
				please = S_FALSE;
			}
		}

		if (Required != 0)
		{
	
			if (!IAT_Resolve(Required, IAT, dll_handles))
			{
				req = E_FAIL;
			}
		}

		if (req == E_FAIL)
			return E_FAIL;
		else
		{
			if (please == S_FALSE)
			{
				return S_FALSE;
			}
			else
			{
				return S_OK;
			}
		}

	}

	HRESULT IAT_LoadTable(DIAT_LIST* IAT, loaded_dlls* dll_handles, DWORD Please, DWORD Required)
	{
		DWORD list[2] = {0, 0};
		if (!CalledOK)
		{
			CalledOK = true;
		}
		HRESULT ret = S_OK;
		HRESULT please = S_OK;
		HRESULT req = S_OK;
		if (Please != 0)
		{
			list[0] = Please;
			if (!IAT_Resolve(list, IAT, dll_handles))
			{
				please = S_FALSE;
			}
		}

		if (Required != 0)
		{
			list[0] = Required;
			if (!IAT_Resolve(list, IAT, dll_handles))
			{
				req = E_FAIL;
			}
		}

		if (req == E_FAIL)
			return E_FAIL;
		else
		{
			if (please == S_FALSE)
			{
				return S_FALSE;
			}
			else
			{
				return S_OK;
			}
		}

	}
}

