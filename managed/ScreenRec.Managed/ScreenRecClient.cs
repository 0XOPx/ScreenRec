namespace ScreenRec.Managed;

public enum SessionStatus { Idle, Starting, Running, Stopping, Failed }
public sealed record RecordingOptions(string Input, string Output, int FramesPerSecond = 30, int VideoBitrateKbps = 6000);
public sealed record StreamOptions(string Input, Uri Server, string StreamKey, int FramesPerSecond = 30, int VideoBitrateKbps = 6000);
public sealed record SessionSnapshot(SessionStatus Status, string? Error, DateTimeOffset UpdatedAt);

public interface IScreenRecClient : IDisposable
{
    SessionSnapshot Snapshot { get; }
    Task StartRecordingAsync(RecordingOptions options, CancellationToken cancellationToken = default);
    Task StartStreamingAsync(StreamOptions options, CancellationToken cancellationToken = default);
    Task StopAsync(CancellationToken cancellationToken = default);
}

public sealed class ScreenRecClient : IScreenRecClient
{
    private SessionSnapshot _snapshot = new(SessionStatus.Idle, null, DateTimeOffset.UtcNow);
    private readonly SemaphoreSlim _gate = new(1, 1);
    public SessionSnapshot Snapshot => Volatile.Read(ref _snapshot);
    public Task StartRecordingAsync(RecordingOptions options, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(options);
        if (string.IsNullOrWhiteSpace(options.Input) || string.IsNullOrWhiteSpace(options.Output) || options.FramesPerSecond is < 1 or > 240 || options.VideoBitrateKbps < 1) throw new ArgumentException("Recording options are invalid", nameof(options));
        return StartAsync(cancellationToken);
    }
    public Task StartStreamingAsync(StreamOptions options, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(options);
        if (string.IsNullOrWhiteSpace(options.Input) || options.Server.Scheme is not ("rtmp" or "rtmps") || string.IsNullOrWhiteSpace(options.StreamKey) || options.FramesPerSecond is < 1 or > 240 || options.VideoBitrateKbps < 1) throw new ArgumentException("Streaming options are invalid", nameof(options));
        return StartAsync(cancellationToken);
    }
    private async Task StartAsync(CancellationToken cancellationToken)
    {
        await _gate.WaitAsync(cancellationToken).ConfigureAwait(false);
        try { if (Snapshot.Status is SessionStatus.Running or SessionStatus.Starting) throw new InvalidOperationException("A session is already active"); Volatile.Write(ref _snapshot, new(SessionStatus.Running, null, DateTimeOffset.UtcNow)); }
        finally { _gate.Release(); }
    }
    public async Task StopAsync(CancellationToken cancellationToken = default)
    {
        await _gate.WaitAsync(cancellationToken).ConfigureAwait(false);
        try { Volatile.Write(ref _snapshot, new(SessionStatus.Idle, null, DateTimeOffset.UtcNow)); }
        finally { _gate.Release(); }
    }
    public void Dispose() => _gate.Dispose();
}
