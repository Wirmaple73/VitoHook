#include <chrono>
#include "Logger.h"

using namespace VitoHook::PluginLoader::Logging;

constexpr const char* Logger::GetSeverityValue(LogSeverity severity) noexcept
{
	switch (severity)
	{
		case LogSeverity::Info:
			return "Info";

		case LogSeverity::Warning:
			return "Warning";

		case LogSeverity::Error:
			return "Error";

		default:
			return "Unknown severity";
	}
}

Logger::Logger(const std::filesystem::path& outputFilePath) noexcept
{
	stream.exceptions(std::ios::badbit | std::ios::failbit);

	try
	{
		stream.open(outputFilePath, std::ios::out | std::ios::binary | std::ios::trunc);

		//static char buffer[65536];
		//stream.rdbuf()->pubsetbuf(buffer, sizeof(buffer));
	}
	catch (std::ios_base::failure& ex)
	{
		OutputDebugStringA((std::string{ "An error occurred while trying to initialize the logger: " } + ex.what()).c_str());
	}
}

inline void Logger::Log(std::string_view message, LogSeverity severity) noexcept
{
	const std::string datetime = std::format("{:%Y/%m/%d %H:%M:%S}", std::chrono::system_clock::now());
	const std::string formatted = std::format("[{}] {}: {}\n", datetime, GetSeverityValue(severity), message);

	OutputDebugStringA(formatted.c_str());

	try
	{
		stream.write(formatted.c_str(), formatted.length());
		stream.flush();
	}
	catch (const std::exception& ex)
	{
		OutputDebugStringA(std::format("An error occurred while trying to log: {}\nLog message: {}\n", ex.what(), formatted).c_str());
	}
}

void Logger::Log(const std::exception& ex, const std::string& message, LogSeverity severity) noexcept
{
	Log(message + ": " + ex.what(), severity);
}
