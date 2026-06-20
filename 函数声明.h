#pragma once
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <iostream>
// 链接 shell32.lib
#pragma comment(lib, "shell32.lib")
// 如果定义了 MYDLL_EXPORTS，说明正在编译 DLL，函数需要导出
#ifdef MYDLL_EXPORTS
#define MYDLL_API __declspec(dllexport)
#else
#define MYDLL_API __declspec(dllimport)
#endif

// 加上 extern "C" 防止 C++ 名称修饰，让函数名更干净
extern "C" MYDLL_API bool RunAsAdmin(const wchar_t* exePath, const wchar_t* params);