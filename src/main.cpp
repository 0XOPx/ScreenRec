#include "screenrec/main_window.hpp"
#include <QApplication>
int main(int argc,char** argv){QApplication app(argc,argv);QApplication::setOrganizationName("OXOP");QApplication::setApplicationName("ScreenRec");screenrec::MainWindow window;window.show();return app.exec();}
