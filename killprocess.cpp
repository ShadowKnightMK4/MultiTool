#include "common.h"
#include "TlHelp32.h"
#include "osver.h"
#include "IAT_PRIV.h"
#include "IAT_NTDLL.H"
#include "PEHeaderHandling.h"
#include <ntstatus.h>
bool _cdecl StringToNumber_ForKillProcess(const char* input, int* output);




bool RemoteExitProcess(int PID, LWAnsiString* output)
{
	return false;

}



bool DebugSnipe(int PIDLIST, int* result, const char** message_result, LWAnsiString* output, loaded_dlls* dlls, DIAT_LIST* imports)
{
	
	return false;
}

bool Phase1_tryTerminateProcess(int targetPID, int* result, const char** message_result, LWAnsiString* output, loaded_dlls* imps, DIAT_LIST* imports)
{
	HANDLE test_handle = 0;
	bool disable_wait = false;
	bool term_attempt = false;
	if (imports->xOpenProcess == 0)
	{
		if (FAILED(IAT_LoadTable(imports, imps, 0, IATLT_OpenProcess)))
		{
			goto clean_error;

		}
	}
	if (imports->xTerminateProcess == 0)
	{
		if (FAILED(IAT_LoadTable(imports, imps, IATLT_TerminateProcess, 0)))
		{
			if (FAILED(IAT_LoadTable(imports, imps, 0, IATLT_NtTerminateProcess)))
			{
				goto clean_error;
			}
		}
	}

	// this either loads nt or skips it to 0. we care alter
	IAT_LoadTable(imports, imps, 0, IATLT_NtTerminateProcess);

	if (imports->xWaitForSingleObject == 0)
	{
		if (FAILED(IAT_LoadTable(imports, imps, 0, IATLT_WaitForSingleObject)))
		{
			disable_wait = true;
		}
	}

	if (imports->xCloseHandle == 0)
	{
		if (FAILED(IAT_LoadTable(imports, imps, 0, IATLT_CloseHandle)))
		{
			goto clean_error;
		}
	}

	test_handle = imports->xOpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, targetPID);
	if (test_handle == INVALID_HANDLE_VALUE)
	{
		if (result != 0)
		{
			*result = -2;
		}
		if (message_result != 0)
		{
			*message_result = "Error: Process is protected from handle opening. Refusing to try to terminate it\r\n";
		}
		if (output != nullptr)
		{
			LWAnsiString_AppendA(output, "Error: Process is protected from handle opening.Refusing to try to terminate it\r\n");
		}
		goto clean_error;
	}


	if (imports->xTerminateProcess != 0)
	{
		if (output != nullptr)
		{
			LWAnsiString_AppendA(output, "Attempting to end the target process.... ");
		}
		term_attempt= imports->xTerminateProcess(test_handle, -1);
	}

	if (term_attempt)
	{
		if (!disable_wait)
		{
			if (imports->xWaitForSingleObject(test_handle, 250) == WAIT_OBJECT_0)
			{
				if (output != nullptr)
				{
					LWAnsiString_AppendA(output, "Failed. Process Still confirmed alive.\r\n");
				}
			}
			else
			{
				if (output != nullptr)
				{
					LWAnsiString_AppendA(output, "Success! Process confirmed doa.\r\n");
				}
			}

			if (imports != nullptr)
			{
				if (imports->xNtTerminateProcess != nullptr)
				{
					if (output != nullptr)
					{
						LWAnsiString_AppendA(output, "Found NT routine, trying that one....");
					}

					imports->xNtTerminateProcess(test_handle, -1);
					if (imports->xWaitForSingleObject(test_handle, 250) == WAIT_OBJECT_0)
					{
						if (output != nullptr)
						{
							LWAnsiString_AppendA(output, "Failed. Process Still confirmed alive.\r\n");
						}
					}
					else
					{
						if (output != nullptr)
						{
							LWAnsiString_AppendA(output, "Success! Process confirmed doa.\r\n");
						}
					}
				}


			}
		}
		else
		{
			if (output != nullptr)
			{
				LWAnsiString_AppendA(output, "Signal sent to Windows to try terminated target process.\r\n");
			}
		}
	}

	if (test_handle != INVALID_HANDLE_VALUE)
	{
		imports->xCloseHandle(test_handle);
	}
	goto done;

clean_error:
	if (result != 0)
	{
		*result = -1;
	}
	if (message_result != 0)
	{
		*message_result = "Error: Unable to load required routines to try terminated a process\r\n";
	}
	if (output != nullptr)
	{
		LWAnsiString_AppendA(output, "Error: Unable to load required routines to try terminated a process\r\n");
		WriteStderr(output);
		return false;
	}
done:
	if (output != nullptr)
	{
		LWAnsiString_AppendA(output, "Command Finished\r\n");
		WriteStderr(output);
	}
	return true;
}

bool SnipeViaPID(int PIDList, int*result, const char** message_result, LWAnsiString* output)
{
	bool ret = false;
	if (output != 0)
	{
		LWAnsiString_AppendA(output, "Attempting to open handle to process: ");
	}
	HANDLE hProcess = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, PIDList);
	if (hProcess == NULL)
	{
		if (output != 0)
		{
			LWAnsiString_AppendA(output, "=>   FAILD!\r\n");
		}
		*message_result = "Either we don't have permssion to open the process or the PID is wrong";
		return ret;
	}
	else
	{
		if (output != 0)
		{
			LWAnsiString_AppendA(output, "=>   SUCCESS!\r\n");
		}
		
		if (TerminateProcess(hProcess, 0) )
		{
			if (output != 0)
			{
				LWAnsiString_AppendA(output, "Attempting call to directly terminate process worked. Confirming process is DOA\r\n");
			}

			DWORD await = WaitForSingleObject(hProcess, 250);
			
			if (await != WAIT_OBJECT_0)
			{
				if (output != 0)
				{
					LWAnsiString_AppendA(output, "Waiting for the process to exit reveals it's still alive.\r\n");
				}
				ret = false;
			}
			else
			{
				if (output != 0)
				{
					LWAnsiString_AppendA(output, "Waiting for the process to exit reveals it's still doa.\r\n");
				}

				ret = true;
			}
		}
		else
		{
			if (output != 0)
			{
				LWAnsiString_AppendA(output, "Attempting call to directly terminate process failed.\r\n");
			}
		}
		CloseHandle(hProcess);
		return ret;
	}
}

bool AskForDebugPriv()
{
	bool ret = false;
	if ((IAT_DynamicLink_TokenPriv_Advapi32(IAT_PRIV_LINKING_ADJUSTTOKENPRIV | IAT_PRIV_LINKING_LOOKUPPRIVA | IAT_PRIV_LINKING_OPENPROCESSTOKEN)) == (IAT_PRIV_LINKING_LOOKUPPRIVA| IAT_PRIV_LINKING_ADJUSTTOKENPRIV | IAT_PRIV_LINKING_OPENPROCESSTOKEN))
	{
		TOKEN_PRIVILEGES Privs;
		LUID luid;
		HANDLE self = 0;
		SetLastError(0);
		if (IAT_OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES, &self))
		{
			if (IAT_LookupPrivilegeValueA(0, SE_DEBUG_NAME, &luid))
			{
				Privs.PrivilegeCount = 1;
				Privs.Privileges[0].Luid = luid;
				Privs.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

				if (IAT_AdjustTokenPriv(self, false, &Privs, 0, 0, 0))
				{
					if (GetLastError() != ERROR_NOT_ALL_ASSIGNED)
					{
						if (GetLastError() == 0)
							ret = true;
						else
							ret = false;
					}
					else
						ret = false;
				}
			}

			CloseHandle(self);
		}

	}
	return ret;
}

bool SnipeViaPID_NtOnly(int PIDList, int* result, const char** message_result, LWAnsiString* output)
{
	if (output)
	{
		LWAnsiString_AppendA(output, "Attempting to use direct call to ntdll to terminate the process\r\n");
	}

	{
		bool ret = false;
		if (IAT_NtTerminateProcess == 0)
		{
			if (output)
			{
				LWAnsiString_AppendA(output, "Skipping the call, due to required routine not found in ntdll.dll \r\n");
			}
			return ret;
		}
		SetLastError(0);
		HANDLE hProcess = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, PIDList);
		if (hProcess != 0)
		{
			if (output)
			{
				LWAnsiString_AppendA(output, "Got Handle to Process ok\r\n");
			}
			auto ok = IAT_NtTerminateProcess(hProcess, 0);
			if (ok == STATUS_SUCCESS)
			{
				if (output)
				{
					LWAnsiString_AppendA(output, "Termiation request sent: ");
				}
				DWORD await = WaitForSingleObject(hProcess, 250);
				if (await == WAIT_OBJECT_0)
				{
					if (output)
					{
						LWAnsiString_AppendA(output, "Wait signled ok. Windows reports process is gone.\r\n");
					}
					ret = true;
				}
				else
				{
					if (await == WAIT_TIMEOUT)
					{
						if (output)
						{
							LWAnsiString_AppendA(output, "Wait Signal Timeout. Windows reports process is alive somehow!?\r\n");
						}
					}
					else
					{
						if (output)
						{
							LWAnsiString_AppendA(output, "Wait Signal Failure. Windows reports process is alive somehow.");
						}

					}
					ret = false;
				}
			}
			else
			{
				if (output)
				{
					LWAnsiString_AppendA(output, "NtTermiateProcess reports failure to send process exit request.");
				}
			}
			if (hProcess != 0) CloseHandle(hProcess);
		}
		else
		{
			if (output)
			{
				LWAnsiString_AppendA(output, "Failed to get handle to try exiting the process\r\n");
			}
		}
		return ret;
	}
}


bool go_for_stuff(loaded_dlls* libs, DIAT_LIST* imports)
{
	if (FAILED(IAT_LoadTable(imports, libs, 0, IATLT_LocalAlloc)))
	{
		return false;
	}
	if (FAILED(IAT_LoadTable(imports, libs, 0, IATLT_lstrcmpiA)))
	{
		return false;
	}
	return true;
}

bool KillProcessNeo(int* result, const char** message_result, const char* argv[], int argc, loaded_dlls* libs, DIAT_LIST* imports)
{

	FetchVersionInfoByod(&GlobalVersionInfo, &VERISON_INFO_IS_UNICODE, libs, imports);

	LWAnsiString* output = LWAnsiString_CreateString(255);


	if (!go_for_stuff(libs, imports))
	{
		if (output != nullptr)
		{
			LWAnsiString_AppendA(output, "There was an error loading imports to try ending the target process(es)");
			WriteStderr(output);
		}
		if (result != nullptr)
		{
			*result = -1;
		}
		if (message_result != nullptr)
		{
			*message_result = "There was an error loading imports to try ending the target process(es)";
		}


		if (output != nullptr)
		{
			LWAnsiString_FreeString(output);
		}
		return false;
	}
	else
	{
		int collection_offset = 0;
		const char** collection = nullptr;

		collection = (const char**)imports->xLocalAlloc(LMEM_ZEROINIT, sizeof(char*) * (argc));
		int collection_size = argc - 3;
		if (collection == nullptr)
		{
			return false;
		}
		else
		{
			for (int i = 2; i < argc; i++)
			{
				{
					collection[collection_offset] = argv[i];
					collection_offset++;
				}
			}


			bool DebugModeConfig = false;
			for (int i = 0; i < collection_size; i++)
			{
				int PID = 0;
				if (StringToNumber_ForKillProcess(collection[i], &PID))
				{
					LWAnsiString_AppendA(output, "Attempting to Stop Process with PID: ");
					LWAnsiString_AppendA(output, collection[i]);
					LWAnsiString_AppendNewLine(output);



					if (PID != 0)
					{
					debug_retry:
						LWAnsiString_AppendA(output, "Current Mode: DebugPriv ");
						if (DebugModeConfig == false)
						{
							LWAnsiString_AppendA(output, "[OFF]\r\n");
						}
						else
						{
							LWAnsiString_AppendA(output, "[ON]\r\n");
						}
						bool res = Phase1_tryTerminateProcess(PID, result, message_result, output, libs, imports);
						if (!res)
						{
							res = DebugSnipe(PID, result, message_result, output, libs, imports);
						}


						if (DebugModeConfig == false)
						{
							if (res == false)
							{
								if (!AskForDebugPriv())
								{
									LWAnsiString_AppendA(output, "Unable to enable SeDebugPriv. Try running as admin.\r\n");
									goto clean;
								}
								else
								{
									DebugModeConfig = true;
									goto debug_retry;
								}
							}
						}
						else
						{
							LWAnsiString_AppendA(output, "Done Attempting to end the process\r\n");
						}

					}
				}
			}



		clean:
			WriteStdout(output);
			LWAnsiString_FreeString(output);

		}
	}
}

bool KillProcess(int* result, const char** message_result, const char* argv[], int argc, loaded_dlls* libs, DIAT_LIST* imports)
{
	return KillProcessNeo(result, message_result, argv, argc, libs, imports);
}