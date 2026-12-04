# ScreenRec

A cross-platform desktop screen recording and live-streaming application built with C++20, Qt 6, FFmpeg, and an optional managed .NET API.

## Project status

ScreenRec is being developed in milestones. The initial implementation provides the application shell, a real FFmpeg process-based recording/RTMP output pipeline, configuration persistence, platform-aware input selection, and automated tests. Native capture backends, secure credential storage, richer device discovery, and the managed API are being added incrementally. A platform is not considered fully supported until its capture and audio backend is implemented and tested on that platform.

## Requirements

- CMake 3.24+
- C++20 compiler
- Qt 6.5+ (Widgets)
- FFmpeg executable available on `PATH`
- .NET 8 SDK for the managed library and its tests

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The initial build requires Qt 6 Widgets. FFmpeg is discovered at runtime, so the application can build without FFmpeg but recording and streaming controls report that it is unavailable. The managed library can be built with `dotnet build managed/ScreenRec.Managed/ScreenRec.Managed.csproj`.

## Recording and streaming

Configure the capture source and output in the application. The FFmpeg backend launches an external FFmpeg process, passes arguments without a shell, and uses the selected output container or RTMP endpoint. Stream keys are held only in process memory for the active session and are never included in diagnostic output. Use a private RTMP(S) endpoint and protect your stream key as a password.

## Platform support

The FFmpeg command backend currently supports Windows desktop capture through `gdigrab`, macOS capture through `avfoundation`, and Linux X11 capture through `x11grab` when the installed FFmpeg build includes those inputs. Wayland/PipeWire portal capture and native Windows Graphics Capture, ScreenCaptureKit, and WASAPI/Core Audio/PipeWire audio capture are not yet implemented. The UI reports backend availability rather than claiming unsupported functionality.

## Tests

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
dotnet test managed/ScreenRec.Managed.Tests/ScreenRec.Managed.Tests.csproj
```

## License

See [LICENSE](LICENSE).