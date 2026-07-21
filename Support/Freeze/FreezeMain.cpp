
#include <windows.h>
#include <Shlwapi.h>
#pragma comment(lib, "shlwapi.lib")
HANDLE stdin;
HANDLE stdout;
HANDLE stderr;

HANDLE TargetProcessHandle;
DWORD TargetProcesssPID;
HANDLE TargetProcessTokenHandle;

typedef BOOL (WINAPI* LookupPrivilegeValueAPtr)(
	  LPCSTR lpSystemName,
	         LPCSTR lpName,
	          PLUID  lpLuid
);

typedef BOOL (WINAPI* AdjustTokenPrivilegesPtr)(
	             HANDLE            TokenHandle,
	            BOOL              DisableAllPrivileges,
	   PTOKEN_PRIVILEGES NewState,
	       DWORD             BufferLength,
	  PTOKEN_PRIVILEGES PreviousState,
	  PDWORD            ReturnLength
);

typedef BOOL (WINAPI* ReadFilePtr)(
	                HANDLE       hFile,
              LPVOID       lpBuffer,
                DWORD        nNumberOfBytesToRead,
     LPDWORD      lpNumberOfBytesRead,
 LPOVERLAPPED lpOverlapped
);

typedef HANDLE (WINAPI* GetStdHandlePtr)(
	DWORD nStdHandle
);

typedef VOID (WINAPI* ExitProcessPtr)(
	UINT uExitCode
);

typedef VOID(WINAPI* SleepPtr)(
	DWORD TimeToSleep
	);

typedef HANDLE(WINAPI* OpenProcessPtr)(
	 DWORD dwDesiredAccess,
	 BOOL  bInheritHandle,
	 DWORD dwProcessId
);

typedef BOOL (WINAPI* DebugActiveProcessPtr)(
	DWORD dwProcessId
);

typedef DWORD(WINAPI* GetLastErrorPtr)(
	);

typedef BOOL(WINAPI* DebugSetProcessKillOnExitPtr)(
	BOOL KillOnExit
);


typedef DWORD(WINAPI* GetCurrentProcessIdPtr)(
	);

typedef HANDLE(WINAPI* GetCurrentProcessTokenPtr)();

typedef BOOL (WINAPI* OpenProcessTokenPtr)(
	  HANDLE  ProcessHandle,
	 DWORD   DesiredAccess,
	 PHANDLE TokenHandle
);
typedef BOOL (WINAPI* CloseHandlePtr)(
	HANDLE hObject
);

typedef BOOL (WINAPI* OpenProcessTokenPtr)(
	  HANDLE  ProcessHandle,
	      DWORD   DesiredAccess,
	      PHANDLE TokenHandle
);

OpenProcessTokenPtr iOpenProcessToken = 0;
CloseHandlePtr iCloseHandle = 0;
DebugSetProcessKillOnExitPtr iDebugSetProcessKillOnExit = 0;
GetLastErrorPtr iGetLastError = 0;
LookupPrivilegeValueAPtr iLookupPrivilegeValueA = 0;
AdjustTokenPrivilegesPtr iAdjustTokenPrivileges = 0;
ReadFilePtr iReadFileA= 0;
GetStdHandlePtr iGetStdHandle = 0;
ExitProcessPtr iExitProcess = 0;
SleepPtr iSleep = 0;
OpenProcessPtr iOpenProcess = 0;
DebugActiveProcessPtr iDebugActiveProcess = 0;
GetCurrentProcessTokenPtr iGetCurrentProcessToken = 0;
GetCurrentProcessIdPtr iGetCurrentProcessId = 0;


HMODULE kernel32 = 0;
HMODULE advapi32 = 0;


HANDLE OpenProcessForQuery(DWORD PID)
{
	HANDLE ret = 0;
	ret = iOpenProcess(PROCESS_QUERY_INFORMATION, FALSE, PID);
	if (ret == 0)
	{
		ret = iOpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, PID);
	}
	return ret;
}

/// <summary>
/// Get a handle for the current process token, returns 0 on error
/// </summary>
/// <returns></returns>
HANDLE GetCurrentProcessTokenHandle()
{
	if (iGetCurrentProcessToken != 0)
	{
		return iGetCurrentProcessToken();
		
	}
	else
	{
		HANDLE selftoken = 0;
		HANDLE self = OpenProcessForQuery(iGetCurrentProcessId());
		if (self != 0)
		{
	
			if (iOpenProcessToken(self, TOKEN_ADJUST_PRIVILEGES, &selftoken))
			{
				
			}

			iCloseHandle(self);
		}
		return selftoken;
	}
}
void LoadStuff()
{
	kernel32 = LoadLibraryA("kernel32.dll");
	
	iCloseHandle = (CloseHandlePtr)GetProcAddress(kernel32, "CloseHandle");
	iGetCurrentProcessId = (GetCurrentProcessIdPtr)GetProcAddress(kernel32, "GetCurrentProcessId");
	iGetLastError = (GetLastErrorPtr)GetProcAddress(kernel32, "GetLastError");
	iDebugActiveProcess = (DebugActiveProcessPtr)GetProcAddress(kernel32, "DebugActiveProcess");
	iDebugSetProcessKillOnExit = (DebugSetProcessKillOnExitPtr)GetProcAddress(kernel32, "DebugSetProcessKillOnExit");
	iSleep = (SleepPtr)GetProcAddress(kernel32, "Sleep");
	iExitProcess = (ExitProcessPtr)GetProcAddress(kernel32, "ExitProcess");
	iGetStdHandle = (GetStdHandlePtr)GetProcAddress(kernel32, "GetStdHandle");
	iReadFileA = (ReadFilePtr)GetProcAddress(kernel32, "ReadFile");
	iOpenProcess = (OpenProcessPtr)GetProcAddress(kernel32, "OpenProcess");
	iGetCurrentProcessToken = (GetCurrentProcessTokenPtr)GetProcAddress(kernel32, "GetCurrentProcessToken");

	advapi32 = LoadLibraryA("advapi32.dll");
	if (advapi32 != 0)
	{
		iOpenProcessToken = (OpenProcessTokenPtr)GetProcAddress(advapi32, "OpenProcessToken");
		iLookupPrivilegeValueA = (LookupPrivilegeValueAPtr)GetProcAddress(advapi32, "LookupPrivilegeValueA");
		iAdjustTokenPrivileges = (AdjustTokenPrivilegesPtr)GetProcAddress(advapi32, "AdjustTokenPrivileges");
	}
}
DWORD StringPID(char* target)
{
	DWORD pid = 0;
	if (target[0] == 'i')
	{
		int offset = 0;
		for (;; offset++)
		{
			if (target[offset] == 0)
			{
				offset--;
				// done
				break;
			}
		}

		DWORD calculation = 1;
		for (int i = offset; i >= 0; i--)
		{
			if ((target[i] >= '0') && (target[i] <= '9'))
			{
				pid += (target[i] - '0') * calculation;
				calculation *= 10;
			}
			else
			{
				if (target[i] == 'i')
				{
					break;
				}
			}
		}
		return pid;
	}
	return (DWORD)-1;
}


/* from https://learn.microsoft.com/en-us/windows/win32/secauthz/enabling-and-disabling-privileges-in-c-- */
BOOL SetPrivilege(
	HANDLE hToken,          // access token handle
	LPCSTR lpszPrivilege,  // name of privilege to enable/disable
	BOOL bEnablePrivilege   // to enable or disable privilege
)
{
	if ((iLookupPrivilegeValueA == 0) || ((iAdjustTokenPrivileges == 0)))
	{
		return FALSE;
	}
	TOKEN_PRIVILEGES tp;
	LUID luid;
	tp.PrivilegeCount = 0;
	tp.Privileges[0].Attributes = 0;
	tp.Privileges[0].Luid.HighPart = tp.Privileges[0].Luid.LowPart = 0;
	if (!iLookupPrivilegeValueA(
		NULL,            // lookup privilege on local system
		lpszPrivilege,   // privilege to lookup 
		&luid))        // receives LUID of privilege
	{
		return FALSE;
	}

	tp.PrivilegeCount = 1;
	tp.Privileges[0].Luid = luid;
	if (bEnablePrivilege)
		tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	else
		tp.Privileges[0].Attributes = 0;

	// Enable the privilege or disable all privileges.

	if (!iAdjustTokenPrivileges(
		hToken,
		FALSE,
		&tp,
		0,
		(PTOKEN_PRIVILEGES)NULL,
		(PDWORD)NULL))
	{
		return FALSE;
	}

	if (iGetLastError() == ERROR_NOT_ALL_ASSIGNED)

	{
		return FALSE;
	}

	return TRUE;
}






#define BYTE_SIZE 256
BYTE HandleBuffer[BYTE_SIZE]{
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

/// <summary>
/// We receive the process to freeze via a int value from stdin and assign it to TargetProcesssPID
/// </summary>
/// <returns></returns>
bool GetProcessTargetPidFromString()
{

	{
		DWORD BytesRed = 0;
		if (iReadFileA(stdin, HandleBuffer, 255, &BytesRed, 0))
		{
			HandleBuffer[BytesRed] = 0;
			DWORD PID = StringPID((char*)HandleBuffer);
			if (PID != 0)
			{
				TargetProcesssPID = PID;
				return true;
			}
		}
		return false;
	}

}



void _cdecl StartUpPoint()
{
	
	LoadStuff();

	stdin = iGetStdHandle(STD_INPUT_HANDLE);
	stdout = iGetStdHandle(STD_OUTPUT_HANDLE);
	stderr = iGetStdHandle(STD_ERROR_HANDLE);

	if (!GetProcessTargetPidFromString())
	{
		iExitProcess(255);
	}
	else
	{
		// step 1
		if (iDebugActiveProcess == 0)
		{
			// failure
			iExitProcess(-1);
		}
		else
		{
			if (iDebugActiveProcess(TargetProcesssPID))
			{
				// ok it attached
				if (iDebugSetProcessKillOnExit != 0)
				{
					// tell windows to go bye when we exit
					if (iDebugSetProcessKillOnExit(TRUE))
					{
						// we're done
						goto finish;
					}
				}
			}
			else
			{
				// ok it didn't attach.
				// could be 32bit vs 64 bit mismeasatch. 
				// could be block from security settings.
				// lets try if priv exists to ask for debug

				HANDLE self_token = GetCurrentProcessTokenHandle();
				if (self_token != 0)
				{
					// ok we got self token - try asking debug priv
					if (SetPrivilege(self_token, "SeDebugPrivilege", TRUE))
					{
						// yay
						if (iDebugActiveProcess(TargetProcesssPID))
						{
							if (iDebugSetProcessKillOnExit != 0)
							{
								// tell windows to go bye when we exit
								if (iDebugSetProcessKillOnExit(TRUE))
								{
									// we're done
								}
							}
							goto finish;
						}
					}
				}
			}
		}
	}

	finish:
	iSleep(2000);
	iExitProcess(0);
	
}