#include <cstdlib>
#include <ctime>

#include <QApplication>
#include <QIcon>

#include "qtconnectthreemenudialog.h"

int main(int argc, char *argv[])
{
  QApplication a(argc, argv);
  a.setWindowIcon(QIcon(":/images/ConnectThreePlayer1.png"));

  //Without this, the computers play the same game each time
  std::srand(static_cast<unsigned int>(std::time(nullptr)));

  ribi::con3::QtMenuDialog w;
  w.show();
  return a.exec();
}
