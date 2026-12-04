# Architecture

## Current implementation

- `src/ui`: Qt Widgets application shell and user controls.
- `src/core/ffmpeg_session.cpp`: isolated FFmpeg subprocess lifecycle and output target construction.
- `src/core/settings.cpp`: QSettings-backed user preferences.
- `managed/ScreenRec.Managed`: .NET API contract and in-process session model.

## Capture backend status

The current native capture path is an FFmpeg CLI adapter. Its input syntax and available formats depend on the FFmpeg build installed by the user. The initial Qt UI selects a basic platform-specific input format. It does not yet enumerate monitors/windows, capture arbitrary regions, mix multiple audio devices, or provide a live preview.

## Planned native adapters

Platform capture implementations should implement a common frame-source interface and be isolated in `capture/windows`, `capture/macos`, and `capture/linux`. Windows should use Windows Graphics Capture/DXGI and WASAPI; macOS should use ScreenCaptureKit and Core Audio; Linux should use XDG Desktop Portal/PipeWire with an X11 fallback. These adapters are not included in this initial milestone.

## FFmpeg lifecycle

The process is launched with a program and argument list rather than shell interpolation. Stream keys are passed as process arguments to FFmpeg, so they may be visible to local process-inspection tools while streaming; a future native libav integration or protected pipe-based credential delivery is needed before claiming strong credential secrecy. Do not enable verbose command-line logging in production.

## UI threading

Qt owns the application window. FFmpeg runs as a child process managed by QProcess, keeping media processing outside the UI thread. The initial implementation still uses a bounded wait during process startup and shutdown; this should move to a fully asynchronous state machine before production use.
