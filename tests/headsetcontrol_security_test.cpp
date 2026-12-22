// Run in an isolated folder, optionally with the pinned helper and a simulated device.
#include "../src/drivers/headsetcontrol.cpp"
#include <cassert>
#include <cstdio>

std::wstring Hex4(USHORT value) {
    wchar_t text[8];
    swprintf(text, 8, L"%04X", value);
    return text;
}
int Clamp100(int value) { return value < 0 ? 0 : (value > 100 ? 100 : value); }

int main(int argc, char**) {
    wchar_t self[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, self, MAX_PATH);
    assert(length && length < MAX_PATH);
    std::wstring directory(self, length);
    directory.resize(directory.find_last_of(L"\\/") + 1);
    assert(FindExe() == directory + L"headsetcontrol.exe");
    assert(SetEnvironmentVariableW(L"WB_HSC_TEST_DEVICE", L"1"));
    int code = -1;
    const auto output = Run(Command(), 5000, &code);
    if (argc == 2) {
        assert(code == 0 && !Parse(output).empty());
    } else {
        assert(code == -1 && output.empty());
    }
    puts("HeadsetControl security check passed");
}
