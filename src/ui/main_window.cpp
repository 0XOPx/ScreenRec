#include "screenrec/main_window.hpp"
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QWidget>
namespace screenrec {
MainWindow::MainWindow(QWidget* p):QMainWindow(p),settings_(SettingsStore::load()){setWindowTitle("ScreenRec | OXOP");resize(900,600);auto* w=new QWidget(this);auto* l=new QVBoxLayout(w);auto* f=new QFormLayout;input_=new QLineEdit("desktop");output_=new QLineEdit(settings_.outputDirectory+"/ScreenRec.mp4");url_=new QLineEdit;url_->setPlaceholderText("rtmps://server/app");key_=new QLineEdit;key_->setEchoMode(QLineEdit::Password);fps_=new QSpinBox;fps_->setRange(1,240);fps_->setValue(settings_.fps);bitrate_=new QSpinBox;bitrate_->setRange(250,100000);bitrate_->setValue(settings_.bitrateKbps);f->addRow("Capture input",input_);f->addRow("Output file",output_);f->addRow("FPS",fps_);f->addRow("Video bitrate (kbps)",bitrate_);f->addRow("RTMP(S) URL",url_);f->addRow("Stream key",key_);l->addLayout(f);auto* row=new QHBoxLayout;auto* r=new QPushButton("Start Recording");auto* s=new QPushButton("Start Streaming");auto* x=new QPushButton("Stop");row->addWidget(r);row->addWidget(s);row->addWidget(x);l->addLayout(row);status_=new QLabel("Idle");l->addWidget(status_);l->addStretch();setCentralWidget(w);connect(r,&QPushButton::clicked,this,&MainWindow::record);connect(s,&QPushButton::clicked,this,&MainWindow::stream);connect(x,&QPushButton::clicked,this,&MainWindow::stop);connect(&session_,&FfmpegSession::stateChanged,this,[this](SessionState v){status_->setText(QString("Session state: %1").arg(static_cast<int>(v)));});}
FfmpegConfig MainWindow::config()const{FfmpegConfig c;c.input=input_->text();c.output=output_->text();c.fps=fps_->value();c.videoBitrateKbps=bitrate_->value();
#ifdef Q_OS_WIN
c.inputFormat="gdigrab";c.input="desktop";
#elif defined(Q_OS_MACOS)
c.inputFormat="avfoundation";c.input="1:none";
#else
c.inputFormat="x11grab";c.input=QString::fromLocal8Bit(qgetenv("DISPLAY"))+"+0,0";
#endif
return c;}
void MainWindow::record(){QString e;if(!session_.startRecording(config(),&e))QMessageBox::critical(this,"Recording failed",e);}
void MainWindow::stream(){QString e;if(!session_.startStreaming(config(),url_->text(),key_->text(),&e))QMessageBox::critical(this,"Streaming failed",e);else key_->clear();}
void MainWindow::stop(){session_.stop();}
}
