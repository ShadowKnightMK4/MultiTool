
#include <windows.h>
#include <Shlwapi.h>
#include <tlhelp32.h>

HANDLE stdin;



#define LOW_NIBBLE (x) (((BYTE)x) & 0x0f)
#define HIGH_NIBBLE (x) ((((BYTE)x) >> 4) & 0x0f)
#define PACK_BYTE (high,low)  (high & 0x0F)<<4 ∣ (low & 0x0F)


#define BYTE_SIZE 128

#ifdef _DEBUG
BYTE HandleBuffer[BYTE_SIZE] = "i19972 s0";
#else

BYTE HandleBuffer[BYTE_SIZE];
/*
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
};*/
#endif


HANDLE TargetProcessHandle;
DWORD TargetProcesssPID;
HANDLE TargetProcessTokenHandle;
DWORD SleepTarget;

typedef NTSTATUS(WINAPI* NtSuspendProcessPtr)(HANDLE Process);
typedef NTSTATUS(WINAPI* NtTerminateProcessPtr)(HANDLE Process, NTSTATUS end);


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
#ifdef DEMO_FLAIR
typedef BOOL (WINAPI* SystemParametersInfoAPtr)(
	      UINT  uiAction,
	      UINT  uiParam,
	 PVOID pvParam,
	   UINT  fWinIni
);
typedef HANDLE(WINAPI* ToolShapshotPtr)(DWORD Flags, DWORD PID);
typedef BOOL(WINAPI* Process32FirstPtr)(HANDLE SnapShot, LPPROCESSENTRY32 lppe);
typedef BOOL(WINAPI* Process32NextPtr)(HANDLE SnapShot, LPPROCESSENTRY32 lppe);
#endif

union WINAPI_STUFF
{
	OpenProcessTokenPtr iOpenProcessToken = 0;
	CloseHandlePtr iCloseHandle;
	DebugSetProcessKillOnExitPtr iDebugSetProcessKillOnExit;
	GetLastErrorPtr iGetLastError;
	LookupPrivilegeValueAPtr iLookupPrivilegeValueA;
	AdjustTokenPrivilegesPtr iAdjustTokenPrivileges;
	ReadFilePtr iReadFileA;
	GetStdHandlePtr iGetStdHandle;
	ExitProcessPtr iExitProcess;
	SleepPtr iSleep;
	OpenProcessPtr iOpenProcess;
	DebugActiveProcessPtr iDebugActiveProcess;
	GetCurrentProcessTokenPtr iGetCurrentProcessToken;
	GetCurrentProcessIdPtr iGetCurrentProcessId;
	NtSuspendProcessPtr NTSuspendProcess;
	NtTerminateProcessPtr NTTerminateProcess;
	VOID* THEVOID;
};


WINAPI_STUFF EXTERN_CALL1, EXTERN_CALL2;

// because we read from STDiN, we need raw unique ptrs;
GetStdHandlePtr iGetStdHandle = 0;
ReadFilePtr iReadFileA = 0;


// always loaded
HMODULE kernel32 = 0;
// re really don't care if this loads but use tokens from here if avaialble.
HMODULE advapi32 = 0;
HMODULE NTDLL = 0;


const char* DB[] = {
	nullptr,			// 0
	"CloseHandle",		// 1
	"GetCurrent",		// 2
	"Process",			// 3
	"Id",				// 4
	"GetLastError",		// 5
	"Debug",			// 6
	"Active",			// 7
	"Set",				//8
	"KillOn",			//9
	"Exit",				//10
	"Open",				//11
	"Token",				//12
	"Lookup",			//13
	"Privilege",		//14
	((const char*)1),	// 15 hard coded case to say copy 14 and add 's'
	"ValueA",			// 16
	"Adjust",			// 17
	((const char*)2),	// 18  hard coded case to say copy 14 and add 'sA'
	"NtSuspend",		// 19
	"Se",				// 20
	"Name",				// 21
	"NTDLL",			// 22
	".dll",				// 23
	"NtTerminate",		// 24
};

/* thanks gemini for this macro*/
#define PACK_4_BYTES(a, b, c, d) ( \
    ((unsigned int)(a) & 0xFF)       | \
   (((unsigned int)(b) & 0xFF) << 8)  | \
   (((unsigned int)(c) & 0xFF) << 16) | \
   (((unsigned int)(d) & 0xFF) << 24)   \
)

#define PACKED_GETCURRENTPROCESSID PACK_4_BYTES ( 2, 3, 4, 0)
#define PACKED_DEBUGACTIVEPROCESS PACK_4_BYTES ( 6, 7, 3, 0)  
#define PACKED_DEBUGKILLONEXIT  PACK_4_BYTES ( 6, 8, 9, 10) 
#define PACKED_EXITPROCESS  PACK_4_BYTES(10, 3, 0, 0 ) 
#define PACKED_OPENPROCESS PACK_4_BYTES(11, 3, 0, 0)
#define PACKED_OPENPROCESSTOKEN PACK_4_BYTES(12, 13, 15, 0)
#define PACKED_ADJUSTPRIV PACK_4_BYTES(17, 12, 15, 0)
#define PACKED_LOOKPRIV PACK_4_BYTES(12, 13, 15, 0)
#define PACKED_GETLASTERROR  PACK_4_BYTES(5, 0, 0, 0) 
#define PACKED_OPENPROCESSTOKEN PACK_4_BYTES(11, 3, 12, 0)
#define PACKED_LOOKPRIV PACK_4_BYTES(13, 14, 16, 0)
#define PACKED_CLOSEHANDLE PACK_4_BYTES(1, 0, 0, 0)


#define PACKED_NTDLL PACK_4_BYTES( 22, 23, 0, 0)
#define PACK_DEBUGPRIV PACK_4_BYTES(20, 6, 14, 0)
#define PACKED_NTSUSPEND PACK_4_BYTES(19, 3, 0, 0)
#define PACKED_NTTERMINATE PACK_4_BYTES(24, 3, 0, 0)


void* _stdcall LoadAPI(HMODULE dll, DWORD index, BOOL WantGetProc)
{
	int i = 0;
	int bytes_coped = 0;
	BYTE* index_stepper = (BYTE*)&index;
	BYTE* stepper = HandleBuffer;
	
	for (;i < 4; i++)
	{
		BYTE id = index_stepper[i];
		const char* copy_target = DB[id];
		//BYTE* stepper = HandleBuffer;
		if (copy_target == nullptr)
		{
			HandleBuffer[bytes_coped] = 0; 
			break;
		}
		else
		{
			if (copy_target <= ((char*)2))
			{
				copy_target = DB[14];
				while ((*copy_target) != 0)
				{
					*stepper = *copy_target;
					stepper++;
					copy_target++;
					bytes_coped++;
				}
				if (DB[id] >= (char*)1)
				{
					*stepper = 's';
					stepper++;
					bytes_coped++;
				}
				if (DB[id] == (char*)2)
				{
					*stepper = 'A';
					stepper++;
					bytes_coped++;
				}

				break;
			}
		}
		while ((*copy_target) != 0)
		{
			*stepper = *copy_target;
			stepper++;
			copy_target++;
			bytes_coped++;
		}
	}
	HandleBuffer[bytes_coped ] = 0;
	if (WantGetProc)
	{
		return GetProcAddress(dll, (const char*)HandleBuffer);
	}
	else
	{
		return HandleBuffer;
	}
}


HANDLE GetCurrentProcessTokenHandleNew()
{
	HANDLE selfProcess = INVALID_HANDLE_VALUE;
	EXTERN_CALL1.iOpenProcess = (OpenProcessPtr)LoadAPI(kernel32, PACKED_OPENPROCESS,true);
	if (EXTERN_CALL1.iOpenProcess == 0)
		return selfProcess;
	else
	{
		EXTERN_CALL2.iGetCurrentProcessId = (GetCurrentProcessIdPtr)LoadAPI(kernel32, PACKED_GETCURRENTPROCESSID,true);
		if (EXTERN_CALL2.iGetCurrentProcessId == 0)
			return selfProcess;

		selfProcess = EXTERN_CALL1.iOpenProcess(PROCESS_QUERY_INFORMATION, FALSE, EXTERN_CALL2.iGetCurrentProcessId());

		if (selfProcess != 0)
		{
			EXTERN_CALL2.iOpenProcessToken = (OpenProcessTokenPtr)LoadAPI(advapi32, PACKED_OPENPROCESSTOKEN, true);
			if (EXTERN_CALL2.iOpenProcessToken == 0)
				return INVALID_HANDLE_VALUE; // and leak the handle because we're trying to keep size low and this is a fire and forgot support tool.
			else
			{
				HANDLE selfToken = INVALID_HANDLE_VALUE;
				if (!EXTERN_CALL2.iOpenProcessToken(selfProcess, TOKEN_ADJUST_PRIVILEGES, &selfToken))
				{
					// close the handle, *if we were importing it that
				}
				return selfToken;
			}
		}
	}
}




DWORD StringParse(char* target, char prefix, char** update)
{
	DWORD pid = 0;

	if (target[0] == prefix)
	{
		int offset = 0;
		for (;; offset++)
		{
			switch (target[offset])
			{
			case  0:
			case ' ':
			case '\t':
				offset--;
				goto next;
			}

		}
		next:
	
		{
			*update = (char*)target + offset + 1;
			for (; ; )
			{
				if ((*update[0] == ' ') || (*update[0] == '\t'))
					*update = (*update + 1);
				else
				{
					if ((*update[0] == 0))
						break;
					else
					{
						break;
					}
				}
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
#define StringSleepLen(x,y) StringParse(x, 's', y)
#define StringPID(x,y) StringParse(x, 'i', y)

// adjusted from the example SetPriv of msdn
BOOL SetPrivilegeNew(
	HANDLE hToken,          // access token handle
	DWORD privIndex,  // LoadApi resolve to run.
	BOOL bEnablePrivilege)   // to enable or disable privilege
	{
		
		EXTERN_CALL2.iLookupPrivilegeValueA = (LookupPrivilegeValueAPtr)LoadAPI(advapi32, PACKED_LOOKPRIV, true);
		if ((EXTERN_CALL2.iLookupPrivilegeValueA == 0))
			return FALSE;
		else
		{
			TOKEN_PRIVILEGES tp;
			LUID luid;
			tp.PrivilegeCount = 0;
			tp.Privileges[0].Attributes = 0;
			tp.Privileges[0].Luid.HighPart = tp.Privileges[0].Luid.LowPart = 0;


			if (!EXTERN_CALL2.iLookupPrivilegeValueA(
				NULL,            // lookup privilege on local system
				(CHAR*)LoadAPI(nullptr, privIndex, false),   // privilege to lookup 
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
			EXTERN_CALL1.iAdjustTokenPrivileges = (AdjustTokenPrivilegesPtr)LoadAPI(advapi32, PACKED_ADJUSTPRIV, true);

			if (!EXTERN_CALL1.iAdjustTokenPrivileges(
				hToken,
				FALSE,
				&tp,
				0,
				(PTOKEN_PRIVILEGES)NULL,
				(PDWORD)NULL))
			{
				return FALSE;
			}
			EXTERN_CALL2.iGetLastError = (GetLastErrorPtr)LoadAPI(kernel32, PACKED_GETLASTERROR, true);
			if (EXTERN_CALL2.iGetLastError != 0)
			{
				if (EXTERN_CALL2.iGetLastError() == ERROR_NOT_ALL_ASSIGNED)
				{
					return FALSE;
				}
			}
			return TRUE;// strictly speaking i find it hard precessed getlasterror will fail .
		}
	}





/// <summary>
/// We receive the process to freeze via a int value from stdin and assign it to TargetProcesssPID
/// </summary>
/// <returns></returns>
bool ProcessCommandLine()
{

	{
		
#ifndef _DEBUG
		DWORD BytesRed = 0;
		if (iReadFileA(stdin, HandleBuffer, 255, &BytesRed, 0))
#else
		DWORD BytesRed = 9;
#endif
		{
			char* newOffset = (char*)HandleBuffer;
			char* nextOFFSET = 0;
			HandleBuffer[BytesRed] = 0;
			DWORD PID = StringPID(newOffset, &nextOFFSET);
			if (PID != 0)
			{
				TargetProcesssPID = PID;
			}

			if (nextOFFSET != 0)
			{
				DWORD SleepId = StringSleepLen(newOffset, &newOffset);
				if (SleepId == 0)
				{
					SleepTarget = INFINITE;
				}
				else
				{
					SleepTarget = SleepId;
				}
			}
			else
			{
				SleepTarget = 2000;
			}

			return true;
		}
		return false;
	}

}

void _cdecl StartUpPoint()
{
	BOOL HaveEscalated = false;
	DWORD ret = 0;
	kernel32 = LoadLibraryA("kernel32.dll");
	advapi32 = LoadLibraryA("advapi32.dll");
	iGetStdHandle = (GetStdHandlePtr)GetProcAddress(kernel32, "GetStdHandle");
	iReadFileA = (ReadFilePtr)GetProcAddress(kernel32, "ReadFile");


	stdin = iGetStdHandle(STD_INPUT_HANDLE);

	if (!ProcessCommandLine())
	{
		ret = 255;
		goto exit_the_thing;
	}
	else
	{
		goto debug_attach;
		
	}

debug_attach:
	// load debug active process
	EXTERN_CALL1.iDebugActiveProcess = (DebugActiveProcessPtr)LoadAPI(kernel32, PACKED_DEBUGACTIVEPROCESS, true);
	if (EXTERN_CALL1.iDebugActiveProcess(TargetProcesssPID))
	{
		// we've attached
		ret = 0;

		// load process kill on exit
		EXTERN_CALL1.iDebugSetProcessKillOnExit = (DebugSetProcessKillOnExitPtr)LoadAPI(kernel32, PACKED_DEBUGKILLONEXIT , true);
		if (EXTERN_CALL1.THEVOID != 0)
		{
			// call if non null
			EXTERN_CALL1.iDebugSetProcessKillOnExit(TRUE);
			ret = 1;
			// set flag 
		}
		// cleanup
		goto exit_the_thing;
	}
	else
	{
		if (!HaveEscalated)
		{
			// we meed to escalate
			HANDLE SelfToken = GetCurrentProcessTokenHandleNew();
			if (SelfToken != INVALID_HANDLE_VALUE)
			{
				// it's good -try asking
				if (SetPrivilegeNew(SelfToken, PACK_DEBUGPRIV, TRUE ))// 0 means special case
				{
					HaveEscalated = true;
					goto debug_attach;
				}
			}
			else
			{
				// failure and we're out of moves
				ret = -1;
				// cleanup
				goto assign_ret_last_error;

			}
		}
		else
		{
			advapi32 = LoadLibraryA( (char*)LoadAPI(nullptr, PACKED_NTDLL, false));
			if (advapi32 != 0)
			{

				EXTERN_CALL2.iOpenProcess = (OpenProcessPtr)LoadAPI(kernel32, PACKED_OPENPROCESS, true);
				// possible nt os. Try suspend vs freeze.
				if (SleepTarget == INFINITE)
				{
					EXTERN_CALL1.NTSuspendProcess = (NtSuspendProcessPtr)LoadAPI(advapi32, PACKED_NTSUSPEND, TRUE);
					TargetProcessHandle = EXTERN_CALL2.iOpenProcess(PROCESS_SUSPEND_RESUME, PROCESS_SUSPEND_RESUME, TargetProcesssPID);
					EXTERN_CALL1.NTSuspendProcess(TargetProcessHandle);// should also terminate process if there
				}
				else
				{
					
					TargetProcessHandle = EXTERN_CALL2.iOpenProcess(PROCESS_TERMINATE, PROCESS_TERMINATE, TargetProcesssPID);
					EXTERN_CALL1.NTTerminateProcess = (NtTerminateProcessPtr)LoadAPI(advapi32, PACKED_NTTERMINATE, TRUE);
					EXTERN_CALL1.NTTerminateProcess(TargetProcessHandle, 0);
				}

				if (TargetProcessHandle != 0)
				{
				
				}
		
			}
			// We've escalated and are out of moves.
			ret = -1;
			// cleanup
			goto assign_ret_last_error;
		}
	}
	// if it gets here

	goto assign_ret_last_error;


	EnumTry:

assign_ret_last_error:
	EXTERN_CALL2.iGetLastError = (GetLastErrorPtr)LoadAPI(kernel32, PACKED_GETLASTERROR ,true);
	if (EXTERN_CALL2.iGetLastError != 0)
	{
		ret = EXTERN_CALL2.iGetLastError();
	}
	goto exit_the_thing;
exit_the_thing:
	if (ret <= 1)
	{
		EXTERN_CALL2.iSleep = (SleepPtr)GetProcAddress(kernel32, "Sleep");
		if (EXTERN_CALL2.iSleep != 0)
		{
			EXTERN_CALL2.iSleep(SleepTarget);
		}
	}
	EXTERN_CALL1.iExitProcess = (ExitProcessPtr)LoadAPI(kernel32, PACKED_EXITPROCESS, true);
	//iExitProcess(255);
	EXTERN_CALL1.iExitProcess(ret);
}
