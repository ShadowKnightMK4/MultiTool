#define _CRT_SECURE_NO_WARNINGS 
#include <windows.h>
#include <memory>
#include <iostream>
/*
* this thing is ment to patch the console sub version to your choice. Now if that crashes or not the app, that's you.
*/
using namespace std;

class WIN32_TARGET
{
public:
	WIN32_TARGET(const wchar_t* x)
	{
		Target = x;
	}

	WIN32_TARGET(const char* x)
	{
		wchar_t* buf;
		size_t len = strlen(x);
		buf = new wchar_t[len + 1];

		mbstowcs(buf, x, len);
		Target = buf;
		delete buf;
	}

	const wchar_t* Get()
	{
		return Target.c_str();
	}
private:
	wstring Target;
};
class WIN32_HANDLE
{
public:
	WIN32_HANDLE(HANDLE x)
	{
		h = x;
	}
	WIN32_HANDLE()
	{
		h = INVALID_HANDLE_VALUE;
	}

	~WIN32_HANDLE()
	{
		if (h != INVALID_HANDLE_VALUE)
			CloseHandle(h);
	}
	void Set(HANDLE x)
	{
		h = x;
	}

	const HANDLE Get() const
	{
		return h;
	}
private:
	HANDLE h;
};

union PE_STUFF
{
	BYTE* Adjust;
	LPVOID TheVoid;
	IMAGE_DOS_HEADER* Dos;
	IMAGE_NT_HEADERS* Nt;
};

// set the major minor to the passed values. Return 0 on ok
DWORD Patch(PE_STUFF Ptr, WORD MajorVersion, WORD MinorVersion)
{
	// sainity check
	if (Ptr.Dos->e_magic != IMAGE_DOS_SIGNATURE)
	{
		cerr << "Error: Signature failure. aka not MZ Not valid exe?" << endl;
		return -1;
	}
	else
	{
		// move to Pe 
		Ptr.Adjust = ((BYTE*)Ptr.TheVoid) + Ptr.Dos->e_lfanew;
	}

	// sanity check
	if (Ptr.Nt->Signature != IMAGE_NT_SIGNATURE)
	{
		cerr << "Error. Nt sig failure. aka MZ for exe is there but PE is NOT?" << endl;
		return -2;
	}

	// machine check (we running win 95 target here - complain if not I386 
	if (Ptr.Nt->FileHeader.Machine != IMAGE_FILE_MACHINE_I386)
	{
		cerr << "Warning: If Targeting Win95, you should probably ensure your machine code emits I386 code. Check your compiler and linker settings.  The exe reports different" << endl;
	}

	// patch!
	Ptr.Nt->OptionalHeader.MajorSubsystemVersion = MajorVersion;
	Ptr.Nt->OptionalHeader.MinorSubsystemVersion = MinorVersion;

	// yea!
	return 0;
}
int main(int argc, char* argv[])
{
	
	// handle for memory map
	WIN32_HANDLE MemoryHandle;

	
	if (argc <= 4)
	{
		cout << "Usage: SetConsoleSubVersion [original exe] [copied exe]  [major version] [minor version]" << endl;
		return -1;
	}
	else
	{
		// firendly neighboor buffers for wchar_t routines that free when outside socpe
		WIN32_TARGET SourceFile(argv[1]);
		WIN32_TARGET DestinFile(argv[2]);
		
		// make a copy of the target
		
		if (!CopyFile(SourceFile.Get(), DestinFile.Get(), false))
		{
			// report error
			cerr << "Unable to copy " << argv[1] << "to " << argv[2] << "in prep for adjusting" << endl;
			cerr << "Last Error reports " << GetLastError() << endl;
			return 2;
		}


		// source file and load it (note we're opening for read write the target
		WIN32_HANDLE InFileHandle;
		InFileHandle.Set(CreateFile(DestinFile.Get(), GENERIC_READ|GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0));

		if (InFileHandle.Get() == INVALID_HANDLE_VALUE)
		{
			// reoprt error
			cerr << "Error can't open the source file. Maybe not existing or ACL blocked open." << endl;
			cerr << "Target location attempt to open is " << argv[1];
			cerr << "Last Error reports " << GetLastError() << endl;
			return 1;
		}

		// assign memory to RAII  to automatiiclle close at end of scope
		MemoryHandle.Set(CreateFileMapping(InFileHandle.Get(), 0, PAGE_READWRITE, 0, 0, 0));

		PE_STUFF Ptr = (PE_STUFF)0;
		// map view
		Ptr.TheVoid = MapViewOfFile(MemoryHandle.Get(), FILE_MAP_WRITE | FILE_MAP_READ, 0, 0, 0);

		if (Ptr.TheVoid != 0)
		{
			// convert the major and minor to ints
			WORD newVersionMajor = atoi(argv[3]);;
			WORD newVersionMinor = atoi(argv[4]);


			// call patch. Patch returns 0 on sucess.
			DWORD ret = Patch(Ptr, newVersionMajor, newVersionMinor);

			// comment and unmap. return
			// also why does this still report TheVoid may be zero. We catch that up north in line Ptr.TheVoid != 0
			FlushViewOfFile(Ptr.TheVoid, 0);
			UnmapViewOfFile(Ptr.TheVoid);
			return ret;
		}

		return 0;
	}




}

