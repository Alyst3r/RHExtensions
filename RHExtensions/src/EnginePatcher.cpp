#include <Engine/RHPCStatus.hpp>
#include <Engine/RHWidgetPortrait.hpp>
#include <SBLibNG/SBResourceManager.hpp>
#include <Util/Logger.hpp>
#include <Util/Util.hpp>

#include <EnginePatcher.hpp>

void EnginePatcher::ApplyPatches()
{
    LOG_INFO("[EnginePatcher] Applying engine patches");

    if (!SBResourceManager::Patch())
        LOG_ERROR("[EnginePatcher] Could not patch SBResourceManager");

    if (!RHPCStatus::Patch())
        LOG_ERROR("[EnginePatcher] Could not patch RHPCStatus");

    if (!RHWidgetPortrait::Patch())
        LOG_ERROR("[RHWidgetPortrait] Could not patch RHPCStatus");

    if (!IncorrectReactionModifierBugfix())
        LOG_ERROR("[EnginePatcher] Could not apply bugfix for incorrect reaction modifier on hard game difficulty");
}

bool EnginePatcher::IncorrectReactionModifierBugfix()
{
    LOG_INFO("[EnginePatcher] Bugfixing incorrect reaction modifier on hard game difficulty");

    uint8_t part1[] = { 0x74, 0x5F };
    uint8_t part2[] = { 0xD9, 0x05, 0xD8, 0x75, 0x67, 0x00, 0xEB, 0xA5 };

    if (!Util::OverwriteBytesAtAddress(reinterpret_cast<void*>(0x4386A3), part1, sizeof(part1)))
        return false;

    return Util::OverwriteBytesAtAddress(reinterpret_cast<void*>(0x438704), part2, sizeof(part2));
}
