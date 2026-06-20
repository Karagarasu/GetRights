#include "pch.h"
#include "函数声明.h"

/**
 * @brief 以管理员权限启动指定程序（提权）
 * @param exePath 需要提权运行的程序完整路径（宽字符字符串）
 * @param params  传递给程序的命令行参数（可选，默认为空字符串）
 * @return bool   提权启动是否成功
 */
bool RunAsAdmin(const wchar_t* exePath, const wchar_t* params) {
    // 初始化 SHELLEXECUTEINFO 结构体
    SHELLEXECUTEINFOW sei = { sizeof(SHELLEXECUTEINFOW) };
    sei.lpVerb = L"runas";           // 关键：请求提权操作
    sei.lpFile = exePath;            // 目标程序路径（直接使用指针）
    sei.lpParameters = params;       // 命令行参数
    sei.hwnd = NULL;
    sei.nShow = SW_NORMAL;           // 正常显示窗口

    // 如果你的程序是无界面的后台程序，可以将 nShow 设为 SW_HIDE，
    // 但注意某些杀软可能会拦截隐藏运行的管理员程序

    // 调用 ShellExecuteEx
    if (!ShellExecuteExW(&sei)) {
        DWORD dwError = GetLastError();
        /* 错误处理代码（可选）
        if (dwError == ERROR_CANCELLED) {
            std::cerr << "用户取消了UAC提权请求。" << std::endl;
        }
        else {
            std::cerr << "提权启动失败，错误码: " << dwError << std::endl;
        }*/
        return 0;
    }

    return 1;
}