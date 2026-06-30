#include <Engine/RHPCStatus.hpp>
#include <Util/DLLConfig.hpp>
#include <Util/Logger.hpp>
#include <Util/OverrideManager.hpp>
#include <Util/Toolbox.hpp>
#include <Util/Util.hpp>

bool RHPCStatus::Patch()
{
    LOG_INFO("[RHPCStatus] Patching function call addresses");

    return Util::OverwriteCallAtAddress(reinterpret_cast<void*>(0x55BE3D), &GetMenuText);
}

WString* __cdecl RHPCStatus::GetMenuText(WString* wstring, uint32_t value)
{
    bool result = false;

    if (sDLLCfg->ShouldUseCustomPeasantNames())
    {
        if (value >= 100 && value < 122)
            result = sOvrMgr->GetPeasantFirstName(wstring);

        if (value >= 122 && value < 144)
            result = sOvrMgr->GetPeasantSurname(wstring);
    }

    if (!result)
        return Toolbox::GetMenuText(wstring, value);

    return wstring;
}

