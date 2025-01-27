#include <iostream>

using namespace std;

int main(int argc, char *argv[]) {

  cout << "Vous avez entré " << argc
       << " arguments :" << endl;

  int i = 0;
  while (i < argc) {
    cout << "- '" << argv[i] << "'"
         << endl;
    i++;
  }

  cout << "That's All, Folks" << endl;
  return 0;
}
