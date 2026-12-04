# Building

Install CMake 3.24+, a C++20 compiler, Qt 6.5+ Widgets, and (for media operation) an FFmpeg build with the capture input appropriate to the host OS.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Build the managed library and run its tests with .NET 8:

```sh
dotnet build managed/ScreenRec.Managed/ScreenRec.Managed.csproj -c Release
dotnet test managed/ScreenRec.Managed.Tests/ScreenRec.Managed.Tests.csproj -c Release
```

Linux Wayland portal/PipeWire capture, native macOS capture, and native Windows capture adapters are not part of this milestone. See `ARCHITECTURE.md` for current limitations.
