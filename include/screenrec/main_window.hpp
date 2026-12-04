#pragma once
#include "screenrec/ffmpeg_session.hpp"
#include "screenrec/settings.hpp"
#include <QMainWindow>
class QLineEdit;class QSpinBox;class QLabel;
namespace screenrec { class MainWindow final:public QMainWindow { Q_OBJECT public: explicit MainWindow(QWidget* parent=nullptr); private slots:void record();void stream();void stop(); private:FfmpegConfig config()const;FfmpegSession session_;AppSettings settings_;QLineEdit* input_{};QLineEdit* output_{};QLineEdit* url_{};QLineEdit* key_{};QSpinBox* fps_{};QSpinBox* bitrate_{};QLabel* status_{}; }; }
