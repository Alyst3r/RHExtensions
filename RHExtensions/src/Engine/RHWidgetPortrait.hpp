#pragma once

#include <SharedDefines.hpp>

#include <Util/WString.hpp>

// forward declarations
class SBFont;
class SBGeoBoundingBox2D;
class SBSimpleTextRenderer;

class RHWidgetPortrait
{
public:
    static bool Patch();

    static int16_t THISCALL RenderText(SBSimpleTextRenderer* thisRenderer, int32_t unused, SBFont* font, WString* text, SBGeoBoundingBox2D* box, uint32_t align, uint16_t subtracted, bool allowMultipleLine);

private:
    RHWidgetPortrait() = delete;
    RHWidgetPortrait(const RHWidgetPortrait&) = delete;
    RHWidgetPortrait(RHWidgetPortrait&&) = delete;
    ~RHWidgetPortrait() = delete;

    RHWidgetPortrait& operator=(const RHWidgetPortrait&) = delete;
    RHWidgetPortrait& operator=(RHWidgetPortrait&&) = delete;
};
