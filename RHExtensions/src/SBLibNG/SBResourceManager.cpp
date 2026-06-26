#include <SBLibNG/SBResourceManager.hpp>
#include <Util/DLLConfig.hpp>
#include <Util/Logger.hpp>
#include <Util/OverrideManager.hpp>
#include <Util/Util.hpp>

bool SBResourceManager::Patch()
{
    LOG_INFO("[SBResourceManager] Patching function call addresses");

    std::vector<void*> getStringForResourceVec
    {
        reinterpret_cast<void*>(0x50F5FA), reinterpret_cast<void*>(0x5233EF), reinterpret_cast<void*>(0x528211),
        reinterpret_cast<void*>(0x52A1AA), reinterpret_cast<void*>(0x52B408), reinterpret_cast<void*>(0x535705),
        reinterpret_cast<void*>(0x53A70F), reinterpret_cast<void*>(0x540E02), reinterpret_cast<void*>(0x5A2EE0),
        reinterpret_cast<void*>(0x5E190A), reinterpret_cast<void*>(0x5E241D)
    };

    return Util::OverwriteCallAtAddressFromVector(getStringForResourceVec, &GetStringForResourceEx);
}

SBResourceManager* SBResourceManager::GetInstance()
{
    return reinterpret_cast<SBResourceManager*>(0x6C1840);
}

bool SBResourceManager::GetStringForResource(SBResourceManager* thisMgr, long_t id, ulong_t subid, WString* string)
{
    return reinterpret_cast<bool (__thiscall*)(SBResourceManager*, long_t, ulong_t, WString*)>(0x6009E0)(thisMgr, id, subid, string);
}

bool THISCALL SBResourceManager::GetStringForResourceEx(SBResourceManager* thisMgr, int32_t unused, long_t id, ulong_t subid, WString* string)
{
    if (!sDLLCfg->ShouldUseOverrideManager())
        return GetStringForResource(thisMgr, id, subid, string);

    if(!sOvrMgr->GetStringForResource(id, subid, string))
        return GetStringForResource(thisMgr, id, subid, string);

    return true;
}
