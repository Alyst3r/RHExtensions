#pragma once

#include <Windows.h>
#include <cstdint>

class Util
{
public:
    // Aleist3r: I hate to have this here but cba to add .inl file for just a single function
    template <typename T>
    static void* ExtractClassNonVirtualMethodAddress(T method)
    {
        static_assert(sizeof(method) == sizeof(void*));

        void* address = nullptr;

        std::memcpy(&address, &method, sizeof(void*));

        return address;
    }

    static void* GetFunctionAddress(const char* moduleName, const char* functionName);
    static bool HookAtVtableIndex(void** vtable, uint32_t index, void* hookFunc, void** originalFunc);
    static bool NoOpBytesAtAddress(void* address, size_t count);
    static bool OverwriteBytesAtAddress(void* address, uint8_t byte, size_t numRepeats);
    static bool OverwriteBytesAtAddress(void* address, uint8_t* byteArray, size_t arraySize);
    static bool OverwriteCallAtAddress(void* address, void* newFuncCallPtr);
    static bool OverwriteCallAtAddressFromVector(std::vector<void*>& address, void* newFuncCallPtr);
    static bool OverwriteUInt32AtAddress(void* address, uint32_t newVal);
    static bool OverwriteUInt32AtAddressFromVector(std::vector<void*>& address, uint32_t newVal);
    static std::vector<uint8_t> StoreBytesFromAddress(void* address, size_t amount);
    static bool SetByteAtAddress(void* address, uint8_t byte);
    static bool WriteCallOrJumpTo(void* fromAddress, void* toAddress, bool isCall = true);

private:
    Util() = delete;
    Util(const Util&) = delete;
    Util(Util&&) = delete;
    ~Util() = delete;

    Util& operator=(const Util&) = delete;
    Util& operator=(Util&&) = delete;
};
