#pragma once

#include <DIAT.H>

#ifndef CONTAINS_TOOL_FUNCTION_PTR
typedef bool (*ToolFunction)(int* result, const char** message_result, const char* argv[], int argc, loaded_dlls* libs, DIAT_LIST* imports);
#define CONTAINS_TOOL_FUNCTION_PTR
#endif

/// <summary>
/// lookup the function pointer for the given flag name. Returns 0 if not found
/// </summary>
/// <param name="flag_name">flag to look up</param>
/// <returns>0 on no match, void* to function of bool name(int* exit_code_to_return, const char*argv[])</returns>
ToolFunction GetFunctionPointer(const char* flag_name);

/// <summary
/// return help text for this flag
/// </summary>
/// <param name="flag_name">flag to look up</param>
/// <returns>const string english description of the flag</returns>
const char* GetFunctionHelp(const char* flag_name);