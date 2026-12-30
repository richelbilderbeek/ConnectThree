#include <cstdlib>
#include <ctime>

#include "connectthreemenudialog.h"

int main(int argc, char * argv[])
{
  //Without this, the computers play the same game each time
  std::srand(static_cast<unsigned int>(std::time(nullptr)));
  const std::vector<std::string> args { ribi::MenuDialog::ConvertArguments(argc,argv) };
  return ribi::con3::MenuDialog().Execute(args);
}
