#pragma once
#include <iostream>

namespace VitoHook::Exceptions
{
	class InvalidHandleException : public std::runtime_error
	{
	public:
		inline InvalidHandleException(const char* message) : std::runtime_error(message) {}
	};

	class PathTooLongException : public std::runtime_error
	{
	public:
		inline PathTooLongException(const char* message) : std::runtime_error(message) {}
	};

	class DllInjectionException : public std::runtime_error
	{
	public:
		inline DllInjectionException(const char* message) : std::runtime_error(message) {}
	};
}
