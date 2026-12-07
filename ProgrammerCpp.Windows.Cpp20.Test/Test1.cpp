#include <ProgrammerCpp.Windows.Cpp20/RAII.unique_obj.h>
#include "CppUnitTest.h"
#include <format>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ProgrammerCppWindowsCpp20Test
{
	TEST_CLASS(Test_unique_obj)
	{
	public:		
		TEST_METHOD(Failure_CloseHandle)
		{
			if (const ProgrammerCpp::Windows::RAII::CloseHandle<INVALID_HANDLE_VALUE> hFile{ /*HANDLE WINAPI*/CreateFileW
			( /*_In_     LPCWSTR               lpFileName           */L"not_found"
			, /*_In_     DWORD                 dwDesiredAccess      */GENERIC_READ
			, /*_In_     DWORD                 dwShareMode          */0UL
			, /*_In_opt_ LPSECURITY_ATTRIBUTES lpSecurityAttributes */nullptr
			, /*_In_     DWORD                 dwCreationDisposition*/OPEN_EXISTING
			, /*_In_     DWORD                 dwFlagsAndAttributes */0UL
			, /*_In_opt_ HANDLE                hTemplateFile        */nullptr
			) }) {

			}
			else {
				const DWORD errCreateFileW = ::GetLastError();
				Logger::WriteMessage(std::format(_CRT_STRINGIZE(CreateFileW) " failed ({}): {}", errCreateFileW, std::system_category().message(static_cast<int>(errCreateFileW))).c_str());
				Assert::Fail(L"CreateFileW failed", LINE_INFO());
			}
		}
		TEST_METHOD(Success_RegCloseKey)
		{
			ProgrammerCpp::Windows::RAII::unique_obj<RegCloseKey> hKey;
			if (const auto errRegOpenKeyA = RegOpenKeyA(HKEY_LOCAL_MACHINE, R"()", &hKey.out_ref())) {
				(void)hKey.release();
				Logger::WriteMessage(std::format(_CRT_STRINGIZE(RegOpenKeyA) " failed ({}): {}", errRegOpenKeyA, std::system_category().message(static_cast<int>(errRegOpenKeyA))).c_str());
				Assert::Fail(L"RegOpenKeyA failed", LINE_INFO());
			}
		}
	};
}
