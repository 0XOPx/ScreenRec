#pragma once
#include <QObject>
#include <QProcess>
namespace screenrec {
enum class SessionState { Idle, Starting, Running, Stopping, Failed };
struct FfmpegConfig { QString inputFormat; QString input; QString output; QString videoSize = "1920x1080"; int fps = 30; int videoBitrateKbps = 6000; int audioBitrateKbps = 160; QString videoCodec = "libx264"; };
class FfmpegSession final : public QObject {
 Q_OBJECT
public:
 explicit FfmpegSession(QObject* parent = nullptr);
 ~FfmpegSession() override;
 bool startRecording(const FfmpegConfig&, QString* error = nullptr);
 bool startStreaming(const FfmpegConfig&, const QString& serverUrl, const QString& streamKey, QString* error = nullptr);
 void stop();
 SessionState state() const noexcept;
signals:
 void stateChanged(screenrec::SessionState);
private:
 bool start(const FfmpegConfig&, const QString&, QString*);
 QProcess process_;
 SessionState state_ = SessionState::Idle;
};
}
Q_DECLARE_METATYPE(screenrec::SessionState)
