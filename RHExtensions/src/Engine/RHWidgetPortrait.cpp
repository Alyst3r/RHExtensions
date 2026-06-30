#include <Engine/RHWidgetPortrait.hpp>
#include <Util/DLLConfig.hpp>
#include <Util/Logger.hpp>
#include <Util/Util.hpp>

#include <vector>

bool RHWidgetPortrait::Patch()
{
    LOG_INFO("[RHWidgetPortrait] Patching function call addresses");

    std::vector<void*> addresses =
    {
        reinterpret_cast<void*>(0x5D8554), reinterpret_cast<void*>(0x5D85CD), reinterpret_cast<void*>(0x5D872C), reinterpret_cast<void*>(0x5D881C),
        reinterpret_cast<void*>(0x5D896E), reinterpret_cast<void*>(0x5D8A60), reinterpret_cast<void*>(0x5D8B8F), reinterpret_cast<void*>(0x5D8C93)
    };

    if (!Util::OverwriteCallAtAddressFromVector(addresses, &RenderText))
        return false;

    return true;
}

int16_t THISCALL RHWidgetPortrait::RenderText(SBSimpleTextRenderer* thisRenderer, int32_t unused, SBFont* font, WString* text, SBGeoBoundingBox2D* box, uint32_t align, uint16_t subtracted, bool allowMultipleLine)
{
    return reinterpret_cast<int16_t (__thiscall*)(SBSimpleTextRenderer*, SBFont*, WString*, SBGeoBoundingBox2D*, uint32_t, uint16_t, bool)>(0x614230)(thisRenderer, font, text, box, align, sDLLCfg->ShouldUseAdjustedPortraitText() ? 5 : subtracted, allowMultipleLine);
}
