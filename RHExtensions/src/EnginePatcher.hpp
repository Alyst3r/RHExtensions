#pragma once

class EnginePatcher
{
public:
    static void ApplyPatches();

private:
    EnginePatcher() = delete;
    EnginePatcher(const EnginePatcher&) = delete;
    EnginePatcher(EnginePatcher&&) = delete;
    ~EnginePatcher() = delete;

    static bool IncorrectReactionModifierBugfix();

    EnginePatcher& operator=(const EnginePatcher&) = delete;
    EnginePatcher& operator=(EnginePatcher&&) = delete;
};
