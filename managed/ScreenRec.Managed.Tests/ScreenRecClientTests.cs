using ScreenRec.Managed;
using Xunit;

public sealed class ScreenRecClientTests
{
    [Fact]
    public async Task StartsAndStopsRecordingSession()
    {
        using var client = new ScreenRecClient();
        await client.StartRecordingAsync(new RecordingOptions("desktop", "capture.mp4"));
        Assert.Equal(SessionStatus.Running, client.Snapshot.Status);
        await client.StopAsync();
        Assert.Equal(SessionStatus.Idle, client.Snapshot.Status);
    }
    [Fact]
    public async Task RejectsInvalidStreamEndpoint()
    {
        using var client = new ScreenRecClient();
        await Assert.ThrowsAsync<ArgumentException>(() => client.StartStreamingAsync(new StreamOptions("desktop", new Uri("https://example.com"), "secret")));
    }
}
