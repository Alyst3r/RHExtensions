#include <SharedDefines.hpp>
#include <Util/Logger.hpp>
#include <Util/Util.hpp>

void* Util::GetFunctionAddress(const char* moduleName, const char* functionName)
{
    LOG_DEBUG("[Util] GetFunctionAddress, module name: %s, function name: %s", moduleName, functionName);

    HMODULE module = GetModuleHandleA(moduleName);

    if (!module)
        return nullptr;

    void* ptr = GetProcAddress(module, functionName);

    return ptr;
}

bool Util::HookAtVtableIndex(void** vtable, uint32_t index, void* hookFunc, void** originalFunc)
{
    LOG_DEBUG("[Util] HookAtVtableIndex, vtable address: 0x%X, index: %u, hooked function address: 0x%X, original function address: 0x%X", reinterpret_cast<uint32_t>(vtable), index, reinterpret_cast<uint32_t>(hookFunc), reinterpret_cast<uint32_t>(vtable[index]));

    DWORD oldProtect = 0;

    if (!VirtualProtect(&vtable[index], sizeof(void*), PAGE_EXECUTE_READWRITE, &oldProtect))
        return false;

    *originalFunc = vtable[index];
    vtable[index] = hookFunc;

    return VirtualProtect(&vtable[index], sizeof(void*), oldProtect, &oldProtect);
}

bool Util::NoOpBytesAtAddress(void* address, size_t count)
{
    LOG_DEBUG("[Util] NoOpBytesAtAddress, address: 0x%X, amount: %u", reinterpret_cast<uint32_t>(address), count);

    return Util::OverwriteBytesAtAddress(address, 0x90, count);
}

bool Util::OverwriteBytesAtAddress(void* address, uint8_t byte, size_t numRepeats)
{
    LOG_DEBUG("[Util] OverwriteBytesAtAddress, address: 0x%X, byte: 0x%X, count: %u", reinterpret_cast<uint32_t>(address), byte, numRepeats);

    DWORD flOldProtect = 0;

    if (!VirtualProtect(address, numRepeats, PAGE_EXECUTE_READWRITE, &flOldProtect))
        return false;

    memset(address, byte, numRepeats);

    return VirtualProtect(address, numRepeats, flOldProtect, &flOldProtect);
}

bool Util::OverwriteBytesAtAddress(void* address, uint8_t* byteArray, size_t arraySize)
{
    LOG_DEBUG("[Util] OverwriteBytesAtAddress, address: 0x%X, arraySize: %u", reinterpret_cast<uint32_t>(address), arraySize);

    for (size_t i = 0; i < arraySize; i++)
        if (!Util::SetByteAtAddress((reinterpret_cast<uint8_t*>(address) + i), byteArray[i]))
            return false;

    return true;
}

bool Util::OverwriteCallAtAddress(void* address, void* newFuncCallPtr)
{
    LOG_DEBUG("[Util] OverwriteCallAtAddress, address: 0x%X, new function call ptr: 0x%X", reinterpret_cast<uint32_t>(address), reinterpret_cast<uint32_t>(newFuncCallPtr));

    int32_t temp = reinterpret_cast<int32_t>(newFuncCallPtr) - reinterpret_cast<int32_t>(address) - 5;
    uint32_t addrAdjusted = reinterpret_cast<uint32_t>(address) + 1;

    return OverwriteUInt32AtAddress(reinterpret_cast<void*>(addrAdjusted), static_cast<uint32_t>(temp));
}

bool Util::OverwriteCallAtAddressFromVector(std::vector<void*>& address, void* newFuncCallPtr)
{
    LOG_DEBUG("[Util] OverwriteCallAtAddressFromVector called");

    for (size_t i = 0; i < address.size(); i++)
        if (!OverwriteCallAtAddress(address[i], newFuncCallPtr))
            return false;

    return true;
}

bool Util::OverwriteUInt32AtAddress(void* address, uint32_t newVal)
{
    LOG_DEBUG("[Util] OverwriteUInt32AtAddress, value at address 0x%X replaced with 0x%X", reinterpret_cast<uint32_t>(address), newVal);

    DWORD flOldProtect = 0;

    if (!VirtualProtect(address, 0x04, PAGE_EXECUTE_READWRITE, &flOldProtect))
        return false;

    *reinterpret_cast<uint32_t*>(address) = newVal;

    return VirtualProtect(address, 0x04, flOldProtect, &flOldProtect);
}

bool Util::OverwriteUInt32AtAddressFromVector(std::vector<void*>& address, uint32_t newVal)
{
    LOG_DEBUG("[Util] OverwriteUInt32AtAddressFromVector called");

    for (size_t i = 0; i < address.size(); i++)
        if (!OverwriteUInt32AtAddress(address[i], newVal - (reinterpret_cast<uint32_t>(address[i]))))
            return false;

    return true;
}

std::vector<uint8_t> Util::StoreBytesFromAddress(void* address, size_t amount)
{
    LOG_DEBUG("[Util] StoreBytesFromAddress, address: 0x%X, capacity: %u", reinterpret_cast<uint32_t>(address), amount);

    if (!address || !amount)
        return {};

    std::vector<uint8_t> temp(amount);

    memcpy(temp.data(), address, amount);

    return temp;
}

bool Util::SetByteAtAddress(void* address, uint8_t byte)
{
    LOG_DEBUG("[Util] SetByteAtAddress, address: 0x%X, byte: 0x%X", reinterpret_cast<uint32_t>(address), byte);

    DWORD flOldProtect = 0;

    if (!VirtualProtect(address, 0x01, PAGE_EXECUTE_READWRITE, &flOldProtect))
        return false;

    memset(address, byte, 0x1);

    return VirtualProtect(address, 0x01, flOldProtect, &flOldProtect);
}

bool Util::WriteCallOrJumpTo(void* fromAddress, void* toAddress, bool isCall/* = true*/)
{
    LOG_DEBUG("[Util] WriteCallOrJumpTo, old address: 0x%X, new address: 0x%X, isCall: %u", reinterpret_cast<uint32_t>(fromAddress), reinterpret_cast<uint32_t>(toAddress), static_cast<uint8_t>(isCall));

    DWORD flOldProtect = 0;
    uint32_t fromAddrAdjusted = reinterpret_cast<uint32_t>(fromAddress) + 1;
    uint32_t jumpAddress = reinterpret_cast<uint32_t>(toAddress) - reinterpret_cast<uint32_t>(fromAddress) - 5;

    if (!VirtualProtect(fromAddress, 0x05, PAGE_EXECUTE_READWRITE, &flOldProtect))
        return false;

    *reinterpret_cast<uint8_t*>(fromAddress) = isCall ? static_cast<uint8_t>(0xE8) : static_cast<uint8_t>(0xE9);
    *reinterpret_cast<uint32_t*>(fromAddrAdjusted) = jumpAddress;

    return VirtualProtect(fromAddress, 0x05, flOldProtect, &flOldProtect);
}
