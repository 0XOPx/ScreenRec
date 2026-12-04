#include "screenrec/settings.hpp"
#include <QSettings>
#include <QStandardPaths>
namespace screenrec { AppSettings SettingsStore::load(){QSettings s("OXOP","ScreenRec");AppSettings v;v.outputDirectory=s.value("output/directory",QStandardPaths::writableLocation(QStandardPaths::MoviesLocation)).toString();v.fps=s.value("video/fps",30).toInt();v.bitrateKbps=s.value("video/bitrateKbps",6000).toInt();return v;}void SettingsStore::save(const AppSettings& v){QSettings s("OXOP","ScreenRec");s.setValue("output/directory",v.outputDirectory);s.setValue("video/fps",v.fps);s.setValue("video/bitrateKbps",v.bitrateKbps);s.sync();} }
