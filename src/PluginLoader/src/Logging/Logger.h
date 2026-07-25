#pragma once
#include "GlobalIncludes/Utils/Win32.h"
#include <string>
#include <fstream>

namespace VitoHook::PluginLoader::Logging
{
	enum class LogSeverity
	{
		Info, Warning, Error
	};

	class Logger  // Not thread safe
	{
	private:
		std::ofstream stream{};

		static constexpr const char* GetSeverityValue(LogSeverity severity) noexcept;

	public:
		explicit Logger(const std::filesystem::path& outputFilePath) noexcept;

		void Log(std::string_view message, LogSeverity severity = LogSeverity::Info) noexcept;

		void Log(const std::exception& ex, const std::string& message, LogSeverity severity = LogSeverity::Error) noexcept;
	};

	static Logger Instance{ Utils::Win32::GetCurrentExecutablePath().parent_path() / L"VhPluginLoader.log" };
}

#define VH_LOG(...) VitoHook::PluginLoader::Logging::Instance.Log(__VA_ARGS__)
