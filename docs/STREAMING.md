# Streaming

The first milestone sends an FFmpeg output to an RTMP or RTMPS endpoint using the FLV muxer. Supply the server application URL and stream key in the UI. The key field is masked and cleared after launch.

The current implementation does not yet provide platform metadata APIs, OAuth, reconnection, health metrics, preview, pause, independent recording and streaming encoders, or secure OS credential vault integration. Stream keys are passed to the FFmpeg child process and may be observable through local process inspection. Treat this as an early development build, not a production streaming client.
