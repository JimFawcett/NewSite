// Cpp_TextFinder_IntegrationTest_Driver.cpp - runs the Cpp_TextFinder integration tests
//
// CMake supplies TEXTFINDER_EXE and TEXTFINDER_FIXTURE; an argument overrides the
// executable, so the suite can be pointed at one built elsewhere.

import std;
import Cpp_TextFinder_IntegrationTest;

int main(int argc, char* argv[]) {
    const std::filesystem::path executable = (argc > 1) ? std::filesystem::path{argv[1]}
                                                        : std::filesystem::path{TEXTFINDER_EXE};

    const int failures = runIntegrationTests(std::cout, executable,
                                             std::filesystem::path{TEXTFINDER_FIXTURE});
    std::cout << (failures == 0 ? "PASS\n" : "FAIL\n");
    return failures == 0 ? 0 : 1;
}
