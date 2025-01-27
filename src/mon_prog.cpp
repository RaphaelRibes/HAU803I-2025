#include <iostream>
#include <fstream>

#include "sequence_biologique.h"

using namespace std;

void lireFichier(string f) {
  ifstream ifs(f);
  if (ifs) {
    cerr << "Fichier '" << f << "' correctement ouvert." << endl;
    size_t ligne, colonne;
    ligne = colonne = 0;

    while (ifs) {
      int c = ifs.get();
      if (c != -1) { // -1 <=> fin de fichier
        cout << "Le caractère à la colonne " << colonne
             << " de la ligne " << ligne
             << " avec le code " << c << " a été lu,"
             << " il correspond au caractère '" << (char) c << "'" << endl;
        if (c == 10) { // 10 <=> '\n'
          ++ligne;
          colonne = 0;
        } else {
          ++colonne;
        }
      }
    }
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
