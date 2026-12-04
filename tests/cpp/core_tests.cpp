#include "screenrec/ffmpeg_session.hpp"
#include <QCoreApplication>
#include <cassert>
int main(int argc,char** argv){QCoreApplication app(argc,argv);screenrec::FfmpegSession s;assert(s.state()==screenrec::SessionState::Idle);screenrec::FfmpegConfig c;QString error;assert(!s.startRecording(c,&error));assert(!error.isEmpty());return 0;}
