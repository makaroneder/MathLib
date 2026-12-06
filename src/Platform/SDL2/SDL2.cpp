#include "SDL2WindowManager.hpp"
#include <Libc/HostFileSystem.hpp>
#include <Libc/HostLogger.hpp>
#include <CPU/FPU/FPU.hpp>
#include <Logger.hpp>
#include <Defer.hpp>
#include <iostream>

void Main(int argc, char** argv, MathLib::FileSystem& fs, MathLib::WindowManager& windowManager);
int main(int argc, char** argv) {
    try {
        MathLib::logger = new MathLib::HostLogger(std::cout);
        if (!MathLib::logger) MathLib::Panic("Failed to create logger");
        defer(delete MathLib::logger);
        MathLib::HostFileSystem fs;
        SDL2WindowManager windowManager;
        Main(argc, argv, fs, windowManager);
        return EXIT_SUCCESS;
    }
    catch (const std::exception& exception) {
        std::cerr << exception.what() << std::endl;
        return EXIT_FAILURE;
    }
}