#include <iostream>
#include <fstream>

#include "sequence_biologique.h"

using namespace std;

void lireFichier(string f) {
  ifstream ifs(f);
  if (ifs) {
    cerr << "Fichier '" << f << "' correctement ouvert." << endl;
    ifs.close();
  } else {
    cerr << "Fichier '" << f << "' n'a pas pu être ouvert correctement." << endl;
  }
}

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
    lireFichier(argv[i]);
  }

  cout << "That's All, Folks" << endl;
  return 0;
}
