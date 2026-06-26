#pragma once

#include <SharedDefines.hpp>

int32_t __stdcall DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved);

class Main
{
public:
    static void OnAttach();
    static void PatchWinMain();

    static int32_t WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int32_t nShowCmd);
    static int32_t __stdcall WinMainEx(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int32_t nShowCmd);

private:
    Main() = delete;
    Main(const Main&) = delete;
    Main(Main&&) = delete;
    ~Main() = delete;

    Main& operator=(const Main&) = delete;
    Main& operator=(Main&&) = delete;
};
