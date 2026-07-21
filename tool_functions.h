#pragma once
#include "common.h"


extern "C" {
	extern bool EmptyBin(int* result, const char** message_result, const char* argv[],  int argc);
	extern bool Run_GetProcessPathFromId(int* result, const char** message_result, const char* argv[], int argc);
	/// <summary>
	/// Reports the OS version data to stdout.
	/// </summary>
	/// <param name="result"></param>
	/// <param name="message_result"></param>
	/// <param name="argv"></param>
	/// <returns></returns>
	extern bool ReportVersionStdout(int* result, const char** message_result, const char* argv[],  int argc);
	extern bool ReportVersionPlatformIDViaExit(int* result, const char** message_result, const char* argv[], int argc);
	extern bool ReportVersionBuildViaExit(int* result, const char** message_result, const char* argv[], int argc);
	extern bool ReportVersionMinorViaExit(int* result, const char** message_result, const char* argv[], int argc);
	extern bool ReportVersionMajorViaExit(int* result, const char** message_result, const char* argv[], int argc);


	extern bool ReportUpTimeAsExitCode(int* result, const char** message_result, const char* argv[], int argc);

	extern bool ReportUpTimeToStdout(int* result, const char** message_result, const char* argv[], int argc);

	extern bool KillProcess(int* result, const char** message_result, const char* argv[], int argc);

	extern bool WhoAmi_WriteStdout_Priv(int* result, const char** message_result, const char* argv[], int argc);
	extern bool WhoAmI_WriteStdout(int* result, const char** message_result, const char* argv[], int argc);

	extern bool ProcessProfileEntryPoint(int* result, const char** message_result, const char* argv[], int argc);
	extern bool CheckSafeLoadPath_PipeStdout(int* result, const char** message_result, const char* argv[], int argc);
	extern bool WhoAmi_WriteStdout_UserGroups(int* result, const char** message_result, const char* argv[], int argc);
#if EXPERIMENT
	// expriemental stuff can be busted, edgy or just plan outside of the normal constrains for the project.

	extern bool WhoAmi_WriteStdout_PrivSystemToken(int* result, const char** message_result, const char* argv[], int argc);
#endif
	extern bool whichdll_entrypoint(int* result, const char** message_result, const char* argv[], int argc);
 
	extern bool SearchPath_EntryPoint(int* result, const char** message_result, const char* argv[], int argc);

	extern bool DeleteOnReboot(int* result, const char** message_result, const char* argv[], int argc);
	extern bool ShowPendingDeletes(int* result, const char** message_result, const char* argv[], int argc);
	
	// this one is actually in tool_functions.cpp
	extern bool ShowInternalPointerSize(int* result, const char** message_result, const char* argv[], int argc);
}



/// <summary>
/// If true , the tool and this app should not procude output beyond exit code
/// </summary>
extern bool SILENCE;

extern bool VERISON_INFO_IS_UNICODE;
extern bool VERSION_INFO_WAS_GOTTON;
