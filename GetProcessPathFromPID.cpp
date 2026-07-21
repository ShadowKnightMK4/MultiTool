#include "common.h"

#include "IAT_BOOSTRAP_LOADER.H"
#include "IAT_DLLS.H"
#include "osver.h"
#include "IAT_NTDLL.H"


typedef BOOL (WINAPI * QueryFullProcessImageNameAPTR)(
	          HANDLE hProcess,
	          DWORD  dwFlags,
	          LPSTR  lpExeName,
	          PDWORD lpdwSize
);

typedef BOOL(WINAPI* QueryFullProcessImageNameWPTR)(
	HANDLE hProcess,
	DWORD  dwFlags,
	LPWSTR  lpExeName,
	PDWORD lpdwSize
	);

typedef DWORD (WINAPI* GetProcessImageFileNameAPTR)(
	 HANDLE hProcess,
	LPSTR  lpImageFileName,
	 DWORD  nSize
);

typedef DWORD(WINAPI* GetProcessImageFileNameWPTR)(
	HANDLE hProcess,
	LPWSTR  lpImageFileName,
	DWORD  nSize
	);

HANDLE inline OpenTargetProcessForQuerying(DWORD ID)
{
	
	HANDLE x = INVALID_HANDLE_VALUE;
	x = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, ID);
	if (x != 0)
	{
		return x;
	}
	else
	{
		x = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, ID);
		return x;
	}
}
bool TryQueryProcess(DWORD PID, LWAnsiString* output, BOOL Append)
{
	/*
	* we probe for existiant of QueryFullProcessImageNameA in kernel32,
	* 
	* and either 
	*/
	QueryFullProcessImageNameAPTR ModernCheck = (QueryFullProcessImageNameAPTR)IAT_GetProcAddress(iatKernel32, "QueryFullProcessImageNameA");

	if (ModernCheck == 0)
	{
		return false;
	}
	else
	{
		BOOL USE_UNICODE = FALSE;
		HANDLE target = OpenTargetProcessForQuerying(PID);
		if (IsInUnicodeEnv)
		{
			void* tmp = (QueryFullProcessImageNameAPTR)IAT_GetProcAddress(iatKernel32, "QueryFullProcessImageNameW");
			if (tmp != 0)
			{
				ModernCheck = (QueryFullProcessImageNameAPTR)tmp;
				USE_UNICODE = TRUE;
			}
		}

		
		DWORD CHARS_NEEDED = 255;


		SetLastError(0);
		LWAnsiString* tmp;
		if (USE_UNICODE)
			tmp = LWAnsiString_CreateStringW(CHARS_NEEDED);
		else
			tmp =  LWAnsiString_CreateStringA(CHARS_NEEDED);
	loop: 
		LWAnsiString_Reserve(tmp, CHARS_NEEDED);
		if (tmp != 0)
		{
			LWAnsiString_MarkLenDirty(tmp);
			if (!ModernCheck(target, 0, tmp->A, &CHARS_NEEDED))
			{
				if (GetLastError() == ERROR_INSUFFICIENT_BUFFER)
				{
					CHARS_NEEDED *= 2;
					goto loop;
				}
				else
				{
					goto clean;
				}
			}
			else
			{
				LWAnsiString_ProbeLength(tmp);
				if (Append)
				{
					if (USE_UNICODE)
					{
						LWAnsiString_AppendW(output, (const wchar_t*)LWAnsiString_ToCStr(tmp));
					}
					else
					{
						LWAnsiString_AppendA(output, LWAnsiString_ToCStr(tmp));
					}
				}
				else
				{
					LWAnsiString_ZeroString(output);
					if (USE_UNICODE)
					{
						LWAnsiString_AppendW(output, (const wchar_t*)LWAnsiString_ToCStr(tmp));
					}
					else
					{
						LWAnsiString_AppendA(output, LWAnsiString_ToCStr(tmp));
					}
				}
			}
		}

	clean:
		if (tmp != 0)
		{
			LWAnsiString_FreeString(tmp);
		}
		if (target != 0)
		{
			CloseHandle(target);
		}
	}
}

bool TryGetProcessImageFile(DWORD PID, LWAnsiString* output, BOOL Append)
{
	GetProcessImageFileNameAPTR ModernCheck = (GetProcessImageFileNameAPTR) IAT_GetProcAddress(iatKernel32, "GetProcessImageFileNameA");
	if (ModernCheck == 0)
	{
		ModernCheck = (GetProcessImageFileNameAPTR)IAT_GetProcAddress(iatKernel32, "K32GetProcessImageFileNameA");
	}

	if (ModernCheck == 0)
	{
		return false;
	}

	BOOL USE_UNICODE = FALSE;

	if (IsInUnicodeEnv)
	{
		VOID* tmp= (GetProcessImageFileNameAPTR)IAT_GetProcAddress(iatKernel32, "GetProcessImageFileNameW");
		if (tmp == 0)
		{
			tmp = (GetProcessImageFileNameAPTR)IAT_GetProcAddress(iatKernel32, "K32GetProcessImageFileNameW");
			if (tmp != 0)
			{
				ModernCheck = (GetProcessImageFileNameAPTR)tmp;
				USE_UNICODE = TRUE;
			}
		}
	
	}

	if (ModernCheck == 0)
		return false;

	HANDLE target = OpenTargetProcessForQuerying(PID);
	if (target == 0)
	{
		return false;
	}

	DWORD size = 255;
	LWAnsiString* tmp = LWAnsiString_CreateString(size);
	buffer_reset:
	LWAnsiString_Reserve(tmp, size);
	if (tmp)
	{
		LWAnsiString_MarkLenDirty(tmp);
		SetLastError(0);
		if (!ModernCheck(target, tmp->A, size))
		{
			if (GetLastError() == ERROR_INSUFFICIENT_BUFFER)
			{
				size *= 2;
				goto buffer_reset;
			}
		}
		LWAnsiString_ProbeLength(tmp);

		if (Append)
		{
			LWAnsiString_AppendNative(output, tmp);
		}
		else
		{
			LWAnsiString_ZeroString(output);
			LWAnsiString_AppendNative(output, tmp);
		}
	}

	if (target != 0)
	{
		CloseHandle(target);
	}
	if (tmp != 0)
	{
		LWAnsiString_FreeString(tmp);
	}
}

bool TryToolSnap32(DWORD PID, LWAnsiString* output, BOOL Append)
{
	return false;
}

bool TryNtQueryInfoProcess(DWORD PID, LWAnsiString* output, BOOL Append)
{
	FetchVersionInfo(&GlobalVersionInfo, &VERISON_INFO_IS_UNICODE);
	if (GlobalVersionInfo.A.dwPlatformId != VER_PLATFORM_WIN32_NT)
	{
		return false;
	}
	else
	{
		if (IAT_DynamicLink_NTDLL(IAT_NTDLL_LINKING_NTQUERYINFOPROCESS) != IAT_NTDLL_LINKING_NTQUERYINFOPROCESS)
		{
			WriteStderr("Unable to link and find the required ntdll routine.... How!?");
			return false;
		}
		else
		{
			LWAnsiString* Target = LWAnsiString_CreateStringW(MAX_PATH + sizeof(UNICODE_STRING));
			if (Target != 0)
			{
				UNICODE_STRING ForwardTarget;
				ForwardTarget.Buffer = Target->W;
				ForwardTarget.Length = 0;
				ForwardTarget.MaximumLength = MAX_PATH - 1;
				DWORD len = 0;

				HANDLE phandle = OpenTargetProcessForQuerying(PID);
			inner_len_check:
				if (phandle != 0)
				{
					if (IAT_NtQueryInformationProcess(phandle, ProcessImageFileName, (VOID*)ForwardTarget.Buffer, (MAX_PATH *sizeof(wchar_t)) + sizeof(UNICODE_STRING), &len) == 0)
					{
						if (ForwardTarget.Buffer != 0)
						{
							if (Append)
							{
								LWAnsiString_AppendW(output, ForwardTarget.Buffer);
							}
							else
							{
								LWAnsiString_ZeroString(output);
								LWAnsiString_AppendW(output, ForwardTarget.Buffer);
							}
						}
						CloseHandle(phandle);
						return true;
					}
					else
					{
						if (len > Target->AllocatedSize)
						{
							LWAnsiString_Reserve(Target, len);
							ForwardTarget.Buffer = Target->W;
							ForwardTarget.Length = 0;
							ForwardTarget.MaximumLength = Target->AllocatedSize - 1;
							goto inner_len_check;
						}
					}
				}
				LWAnsiString_FreeString(Target);
			}
			return false;
		}
	}
}
/// <summary>
/// 
/// </summary>
/// <param name="PID">PID to check</param>
/// <param name="output">store here</param>
/// <param name="Append">if true, the location is appendend. If false, the content is wipped with the location instead</param>
/// <returns></returns>
bool GetProcessPathFromPID(DWORD PID, LWAnsiString* output, BOOL Append)
{


	return false;

}


bool Run_GetProcessPathFromId(int* result, const char** message_result, const char* argv[], int argc)
{
	bool ret = false;
	LWAnsiString* output = LWAnsiString_CreateString(255);
	LWAnsiString* Location = LWAnsiString_CreateString(255);

	DWORD PID = 0;
	if (!StringToNumber(argv[2], (int*)&PID))
	{
		LWAnsiString_AppendW(output, L"Error getting the PID to read location from.");
		ret = false;
	}
	else
	{
		if (!Location)
		{
			goto clean;
		}
		if (PID == 0)
			PID = GetCurrentProcessId();

		LWAnsiString_AppendA(output, "The process with PID: [");
		LWAnsiString_AppendA(output, argv[2]);

		ret = TryQueryProcess(PID, Location, TRUE);

		if (!ret)
		{
			ret = TryGetProcessImageFile(PID, Location, TRUE);
		}

		if (!ret)
		{
			ret = TryGetProcessImageFile(PID, Location, TRUE);
		}

		if (!ret)
		{
			ret = TryToolSnap32(PID, Location, TRUE);
		}



		LWAnsiString_AppendA(output, "] was spawned from a file located at=> [");
		if (!ret)
		{
			LWAnsiString_AppendA(output, "Failed to get location");
		}
		else
		{
			LWAnsiString_AppendNative(output, Location);
		}
		LWAnsiString_AppendWithNewLineA(output,"]");

		WriteStdout(output);
	}
clean:
	if (Location)
	{
		LWAnsiString_FreeString(Location);
	}
	if (output)
	{
		LWAnsiString_FreeString(output);
	}
	return ret;
}