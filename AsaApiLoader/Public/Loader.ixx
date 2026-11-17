module;
#include <filesystem>
#include <Windows.h>
#include <iostream>
#include <string>
export module Loader;

export import :Text;
export import :Log;
export import :Inject;

export namespace loader
{
	[[nodiscard]] auto get_exe_path() -> std::filesystem::path
	{
		// The size passed to GetModuleFileName is in characters, not bytes. Grow the
		// buffer until the whole path fits, so paths longer than MAX_PATH also work.
		std::basic_string<TCHAR> buffer(MAX_PATH, TEXT('\0'));
		for (;;)
		{
			const auto length = GetModuleFileName(NULL, buffer.data(), static_cast<DWORD>(buffer.size()));
			if (length == 0)
				return {};
			if (length < buffer.size())
			{
				buffer.resize(length);
				break;
			}
			if (buffer.size() >= 32768)
				return {};
			buffer.resize(buffer.size() * 2);
		}
		return std::filesystem::path(buffer).parent_path();
	}

	[[nodiscard]] auto find_api_directory() -> std::filesystem::path
	{
		return get_exe_path()/(TEXT(R"(ArkApi)"));
	}
	[[nodiscard]] auto find_dll() -> std::filesystem::path
	{
		return find_api_directory()/(TEXT(R"(AsaApi.dll)"));
	}

	[[nodiscard]] auto find_server() -> std::filesystem::path
	{
		return get_exe_path()/(TEXT(R"(ArkAscendedServer.exe)"));
	}
}