#include <Util/CommandLineParser.hpp>
#include <Util/DLLConfig.hpp>
#include <Util/Logger.hpp>
#include <Util/OverrideManager.hpp>
#include <Util/Util.hpp>

#include <Main.hpp>
#include <EnginePatcher.hpp>

void Main::OnAttach()
{
    LOG_DEBUG("[Main] OnAttach called");

    PatchWinMain();
    EnginePatcher::ApplyPatches();

    if (sDLLCfg->ShouldUseOverrideManager())
        sOvrMgr->Initialize();
}

void Main::PatchWinMain()
{
    LOG_DEBUG("[Main] PatchWinMainPointer called");

    if (!Util::OverwriteCallAtAddress(reinterpret_cast<void*>(0x643960), &WinMainEx))
        LOG_ERROR("[Main] Unable to patch WinMain call address");
    else
        LOG_INFO("[Main] WinMain call address patched successfully");

    Util::OverwriteUInt32AtAddress(reinterpret_cast<void*>(0x40A301), reinterpret_cast<uint32_t>(gReleaseName));
    Util::OverwriteUInt32AtAddress(reinterpret_cast<void*>(0x40A311), reinterpret_cast<uint32_t>(gReleaseName));

    if (sDLLCfg->ShouldUseCustomCommandLineParser())
    {
        if (!Util::WriteCallOrJumpTo(reinterpret_cast<void*>(0x40A7AF), &CmdLineParser::EvaluateArguments))
            LOG_ERROR("[Main] Unable to patch in call to \"CmdLineParser::EvaluateArguments\"");
        else
        {
            LOG_INFO("[Main] Call to \"CmdLineParser::EvaluateArguments\" in WindowsMain patched in successfully");

            uint8_t byteArray[] = { 0xEB, 0x5E };

            Util::OverwriteBytesAtAddress(reinterpret_cast<void*>(0x40A7B4), byteArray, sizeof(byteArray));
        }
    }
}

int32_t Main::WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int32_t nShowCmd)
{
    return reinterpret_cast<int32_t (__stdcall*)(HINSTANCE, HINSTANCE, LPSTR, int32_t)>(0x40A230)(hInstance, hPrevInstance, lpCmdLine, nShowCmd);
}
int32_t __stdcall Main::WinMainEx(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int32_t nShowCmd)
{
    LOG_DEBUG("[Main] WinMainEx called");

    if (sDLLCfg->ShouldUseCustomCommandLineParser())
        sCmdLineParser->FillArguments();

    return WinMain(hInstance, hPrevInstance, lpCmdLine, nShowCmd);
}

int32_t __stdcall DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
    if (fdwReason == DLL_PROCESS_ATTACH)
    {
        LOG_INFO("[Main] Extension.dll: DLL_PROCESS_ATTACH");

        DisableThreadLibraryCalls(hinstDLL);
        Main::OnAttach();
    }

    return 1;	
}
