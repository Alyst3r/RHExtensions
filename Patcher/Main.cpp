#include <array>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <filesystem>
#include <fstream>
#include <vector>

static std::fstream rh_exe;

template <typename T>
void write_pos(std::streampos pos, T value)
{
    rh_exe.clear();
    rh_exe.seekg(0);
    rh_exe.seekp(pos);
    rh_exe << value;
}

static void write_pos(std::streampos pos, std::vector<uint8_t> const& values)
{
    rh_exe.clear();
    rh_exe.seekg(0);
    rh_exe.seekp(pos);
    for (uint8_t v : values)
        rh_exe << v;
}

static void write_pos_n(std::streampos pos, uint8_t value, size_t n)
{
    rh_exe.clear();
    rh_exe.seekg(0);
    rh_exe.seekp(pos);
    for (size_t i = 0; i < n; i++)
        rh_exe << value;
}

int32_t main(int32_t argc, char** argv)
{
    std::string exe;

    if (argc < 2)
    {
        std::cout << "Exe not found!\n";

        return 1;
    }

    exe = argv[1];

    rh_exe = std::fstream(exe, std::ios::in | std::ios::out | std::ios::binary);

    if (!rh_exe)
    {
        std::cout << "Exe not found!\n";

        return 1;
    }

    // applies Large Address Aware flag - so called 4GB patch
    write_pos<uint8_t>(0x126, 0x23);

    // patches in custom dll loading
    write_pos(0x2438AB, { 0xE9, 0xA1, 0xB0, 0xFF, 0xFF, 0x90 });
    write_pos(0x23E951, { 0x68, 0x81, 0xC7, 0x63, 0x00, 0xE9, 0x46, 0xEF, 0xFF, 0xFF });
    write_pos(0x23D8A1, { 0xFF, 0x15, 0xA0, 0x70, 0x67, 0x00, 0x31, 0xC0, 0xE9, 0x83, 0xFB, 0xFF, 0xFF });
    write_pos(0x23D431, { 0xFF, 0x15, 0xB4, 0x71, 0x67, 0x00, 0xE9, 0x75, 0x64, 0x00, 0x00 });
    write_pos(0x23C781, { 0x45, 0x78, 0x74, 0x65, 0x6e, 0x73, 0x69, 0x6f, 0x6e, 0x2e, 0x64, 0x6c, 0x6c, 0x00 });

    std::cout << "Exe has been patched.\n";

    return 0;
}
