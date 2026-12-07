#include "pch.h"
#include "CppUnitTest.h"
#include "..\..\Support\DIAT\DIAT.H"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace DIATtests
{
	TEST_CLASS(DIATtests)
	{
	public:
		
		TEST_METHOD(TryLoadShellBinA)
		{
			DIAT_LIST Imports = {};
			loaded_dlls dlls = {};
			auto result = IAT_LoadTable(&Imports,&dlls, IATLT_SHELLEMPTYBIN_A, 0);

			Assert::IsTrue(result == S_OK);

		}

		TEST_METHOD(TryLoadShellBinW)
		{
			DIAT_LIST Imports = {};
			loaded_dlls dlls = {};
			auto result = IAT_LoadTable(&Imports, &dlls, IATLT_SHELLEMPTYBIN_W, 0);

			Assert::IsTrue(result == S_OK);

		}
	};
}
