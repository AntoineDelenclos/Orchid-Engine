# OrchidEngine

Orchid Engine is a 3D engine made in C++/OpenGL.

![img.png](img.png)

First time configuration:

This project use CMake with the MinGW toolchain.

Either :
- Create (if not already done) the following environment variable VCPKG_ROOT which roots to {USER}\vcpkg, by putting your {mingw\bin} path into your PATH and then adding {VCPKG_ROOT} to your PATH
- OR put in the CMake config options -DCMAKE_TOOLCHAIN_FILE=/Users/antoine/vcpkg/scripts/buildsystems/vcpkg.cmake if you prefer to let the vcpkg.json file add the dependencies for you.
