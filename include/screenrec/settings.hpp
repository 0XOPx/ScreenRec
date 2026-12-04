#pragma once
#include <QString>
namespace screenrec { struct AppSettings { QString outputDirectory; int fps=30; int bitrateKbps=6000; }; class SettingsStore { public: static AppSettings load(); static void save(const AppSettings&); }; }
