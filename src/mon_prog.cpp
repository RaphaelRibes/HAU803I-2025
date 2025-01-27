#include <iostream>
#include <fstream>

#include "sequence_biologique.h"

using namespace std;

void usage(string progname) {
  cerr << "Usage: " << progname
       << " <fichier> [ <fichier> ...]"
       << endl;
}

int main(int argc, char *argv[]) {

  if (argc <= 1) {
    usage(argv[0]);
    return 1;
  }

  for (int i = 1; i < argc; ++i) {
    ifstream ifs(argv[i]);
    if (ifs) {
      cerr << "Fichier '" << argv[i] << "' correctement ouvert." << endl;
      ifs.close();
    } else {
      cerr << "Fichier '" << argv[i] << "' n'a pas pu être ouvert correctement." << endl;
    }
  }

  cout << "That's All, Folks" << endl;
  return 0;
}
