# Amber's Demonstration Client

Amber's Demonstration Client (`amber.exe`) is a small executable used to
demonstrate building and testing an EXE using Visual Studio, CMake, and `vcpkg`
when there are transitive dependencies.

Amber's Demonstration Client has the following direct dependencies:

 - [Maggie's Demonstration Library](https://github.com/jme2041/maggie): A
   simple compiled library (C++ with an `extern "C"` interface) that can be
   built as a DLL (`maggie.dll`) or static library (`maggie.lib`).
 - [Treasure's Demonstration Library](https://github.com/jme2041/treasure): A
   simple C++23 header-only library (`treasure.h`).
 - [Windows Implementation Library](https://github.com/microsoft/wil) (WIL). A
   header-only C++ library developed by Microsoft that is designed to simplify
   using Windows APIs and system resources.

Amber's Demonstration Client has the following transitive dependencies.
 - WIL: Via both `maggie` and `treasure`.
 - [fmt](https://github.com/fmtlib/fmt): Via `maggie`.

When multiple dependencies depend on the same library (WIL in this example), it
is generally recommended to consume dependencies via a package manager such as
`vcpkg`. This ensures that only one copy of the repeated dependency is included
when building the client, assuming that all consumers can use the same version
of the repeated dependency. This is advantageous over other methods where
multiple copies of the same version of the repeated dependency are included in
the source tree (e.g., git submodules).

# Getting Started

Requirements:

Requirements:

 - [Microsoft Windows](https://www.microsoft.com/en-us/windows): `amber`,
   `maggie`, and `treasure` are developed and tested on x86-64 versions of
   Windows 11.
 - [Visual Studio](https://visualstudio.microsoft.com/): The "Desktop
   development with C++" workload and "C++ CMake tools for Windows" optional
   package are required. If building with Clang, the "C++ Clang tools for
   Windows" optional package is also required. `amber`, `maggie`, and
   `treasure` are developed and tested using Visual Studio 2026.
 - [CMake](https://cmake.org/): Version 3.31 or newer. If building in Visual
   Studio, the CMake that is bundled with Visual Studio is sufficient. If
   building via the command prompt, a standalone CMake installation is also
   needed. `amber`, `maggie`, and `treasure` are developed and tested using
   CMake 3.31, 4.1, and 4.2.
 - [vcpkg](https://github.com/microsoft/vcpkg): `amber`, `maggie`, and
   `treasure` are developed and tested using the 2025.12.12 and newer releases.

# Building Amber's Demonstration Client

To obtain the source code, use:

```cmd
git clone https://github.com/jme2041/amber
```

The use of CMake presets for configuration, building, and testing is
recommended. The following CMake presets are available in
[CMakePresets.json](CMakePresets.json). All presets target the x86-64
architecture. The presets differ by build type (debug or release), compiler
(MSVC or Clang), how `vcpkg` dependencies are built and linked to `amber.exe`,
and how the C and C++ runtime is linked to the dependencies and `amber.exe`.

| Preset                        | Build Type | Compiler       | Dependencies | Runtime |
| ----------------------------- | ---------- | -------------- | ------------ | ------- |
| `x64-Debug-MSVC-Shared`       | Debug      | `cl.exe`       | DLL          | DLL     |
| `x64-Debug-MSVC-Static`       | Debug      | `cl.exe`       | Static       | Static  |
| `x64-Debug-MSVC-Static-MD`    | Debug      | `cl.exe`       | Static       | DLL     |
| `x64-Debug-Clang-Shared`      | Debug      | `clang-cl.exe` | DLL          | DLL     |
| `x64-Debug-Clang-Static`      | Debug      | `clang-cl.exe` | Static       | Static  |
| `x64-Debug-Clang-Static-MD`   | Debug      | `clang-cl.exe` | Static       | DLL     |
| `x64-Release-MSVC-Shared`     | Release    | `cl.exe`       | DLL          | DLL     |
| `x64-Release-MSVC-Static`     | Release    | `cl.exe`       | Static       | Static  |
| `x64-Release-MSVC-Static-MD`  | Release    | `cl.exe`       | Static       | DLL     |
| `x64-Release-Clang-Shared`    | Release    | `clang-cl.exe` | DLL          | DLL     |
| `x64-Release-Clang-Static`    | Release    | `clang-cl.exe` | Static       | Static  |
| `x64-Release-Clang-Static-MD` | Release    | `clang-cl.exe` | Static       | DLL     |

Here is an example of how to configure, build, and install the EXE. For the DLL
builds (`-Shared`), the dependent DLLs are also installed. The build and
installation directories are specified in `CMakePresets.json` and can be
overridden by creating a `CMakeUserPresets.json` in the project's root
directory and specifying `binaryDir` and `installDir`. Run the following from
an architecture-specific (i.e., x64 for these examples) Visual Studio developer
command prompt from the project's root directory (i.e., the directory that
contains the top-level `CMakeLists.txt`). This example uses the
`x64-Debug-MSVC-Shared` CMake preset.

```
cmake --preset=x64-Debug-MSVC-Shared
cmake --build --preset=x64-Debug-MSVC-Shared
cmake --build --preset=x64-Debug-MSVC-Shared --target install
```

To configure, build, and install using the Visual Studio IDE, use the option to
open a local folder and select the directory that contains the top-level
`CMakeLists.txt`.

# License

Amber's Demonstration Client is released under the MIT license. For details,
see [LICENSE.txt](LICENSE.txt).

`maggie`, `treasure`, `wil`, and `fmt` are all released under the MIT License
and are used in accordance with that license.
