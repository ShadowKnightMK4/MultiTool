#include "common.h"
#include "DIAT.H"

typedef int (WINAPI* SHEmptyRecycleBinA_PTR)(
	HWND   hwnd,
	LPCWSTR pszRootPath,
	DWORD  dwFlags
	);

extern "C" {
#define SHELL32_FAIL -1
#define SHELL32_NO_EMPTYBINA -2

	bool EmptyBinNeo(int* result, LWAnsiString* MessageOut, loaded_dlls* load_dlls, DIAT_LIST* ImportList, const char* argv[], int argc)
	{
		char templ[4];
		templ[0] = 'A';
		templ[1] = ':';
		templ[2] = '\\';
		templ[3] = 0;
		HRESULT ret = 0;
		bool some_fail = false;
		*result = E_FAIL;
		if (SUCCEEDED(IAT_LoadTable(ImportList, load_dlls, IATLT_SHELLEMPTYBIN_A, IATLT_SHELLEMPTYBIN_A)))
		{
			if (argc >= 3)
			{
				bool Sqelch = false;
				int s_i = -1;
				for (int i = 2; i < argc; i++)
				{
					if (argv[i][0] == '-')
					{
						if (argv[i][2] == 's')
						{
							Sqelch = true;
							s_i = i;
							break;
						}
					}
				}

				for (int i = 2; i < argc; i++)
				{
					if (Sqelch)
					{
						if (s_i == i) continue;
					}
					const char letter = argv[i][0];
					if (letter >= 'A' && (letter <= 'Z'))
					{
						LWAnsiString_AppendA(MessageOut, "Attempting to Empty recycling bin for ");
						templ[0] = letter;
						LWAnsiString_AppendA(MessageOut, templ);
						LWAnsiString_AppendA(MessageOut, " Drive\r\n");
						DWORD args = 0;
						if (Sqelch)
						{
							args = SHERB_NOCONFIRMATION | SHERB_NOPROGRESSUI | SHERB_NOSOUND;
						}
						ret = ImportList->xSHEmptyRecycleBinA(NULL, NULL, args);
						if (FAILED(ret))
						{
							some_fail = true;
							LWAnsiString_AppendA(MessageOut, "There was an error trying to empty the recycling bin for drive ");
							LWAnsiString_AppendA(MessageOut, templ);
							LWAnsiString_AppendA(MessageOut, " Drive\r\n");
						}
						else
						{
							LWAnsiString_AppendA(MessageOut, "Routine reports success when trying to empty the recycling bin for drive ");
							LWAnsiString_AppendA(MessageOut, templ);
							LWAnsiString_AppendA(MessageOut, " Drive\r\n");
						}
					}
				}
			}
			else
			{
				LWAnsiString_AppendA(MessageOut, "Attempting to Empty the recycling bin for all available drives\r\n");
				 ret = ImportList->xSHEmptyRecycleBinA(NULL, NULL, 0);
				*result = ret;
				if (FAILED(ret))
				{
					LWAnsiString_AppendA(MessageOut, "There was an error trying to empty the recycling bin\r\n");
				}
				else
				{
					LWAnsiString_AppendA(MessageOut, "Empty the recycling bin reports no errors in doing that!\r\n");
				}
			}
		}
		else
		{
			LWAnsiString_AppendA(MessageOut, "Error: Unable to find required shell32 routine to empty the recycling bin ");
			*result =  -1;
			return false;
		}
		if (FAILED(*result))
		{
			return false;
		}
		return true;
	}
	/// <summary>
	/// Empty the recycle bin using SHEmptyRecycleBinA.  If SILENCE is true, it will not show any UI
	/// </summary>
	/// <param name="result">if not null, will have a negative value on error and 0 on ok.</param>
	/// <param name="message_result">If not null, will be pointed to a read only ANSI string stating what happened.</param>
	/// <param name="argv">part of the tool protocol. not actually used currently with this. yes pass the argv from main()</param>
	/// <param name="argc">part of the tool protocol.  Yes pass argc from main()</param>
	/// <returns>True if it worked and false if something went bad.  Message is set to something suitable for console/stdout. Result too.</returns>
	/// <remarks> if the return value is not -1, -2, lookup the return values for SHEmptyRecycleBinA.</remarks>
	bool EmptyBin(int* result, const char** message_result, const char* argv[], int argc, loaded_dlls* libs, DIAT_LIST* imports)
	{



		LWAnsiString* tmp =  LWAnsiString_CreateString(255);

		bool ret = EmptyBinNeo(result, tmp,libs , imports, argv, argc);
		WriteStdout(tmp);

		LWAnsiString_FreeString(tmp);
		return ret;
	}
}

