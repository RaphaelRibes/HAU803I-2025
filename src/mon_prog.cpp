#include <iostream>
#include <fstream>
#include <limits>

#include "sequence_biologique.h"

using namespace std;

void parseError(string fname, size_t ligne, size_t colonne, char c) {
  cerr << "Avertissement: fichier '" << fname << "' mal formé." << endl
       << "Le caractère '" << c << "' a été trouvé à la ligne " << (ligne + 1) << " et à la colonne " << (colonne + 1) << " mais n'était pas attendu." << endl;
}

void lireFichier(string f) {
  ifstream ifs(f.c_str());
  if (ifs) {
    cerr << "Fichier '" << f << "' correctement ouvert." << endl;
    size_t ligne, colonne;
    ligne = colonne = 0;

    bool nouvelle_sequence = true;
    SequenceBiologique sb;
    while (ifs) {
      int c = ifs.peek();
      bool char_consummed = false;
      if (c != -1) { // -1 <=> fin de fichier
        // cout << "Le caractère à la colonne " << colonne
        //      << " de la ligne " << ligne
        //      << " avec le code " << c << " a été lu,"
        //      << " il correspond au caractère '" << (char) c << "'" << endl;
        if (nouvelle_sequence) {
          c = ifs.get();
          char_consummed = true;
          if (c > 32) { // Donc caractère visible
            if (colonne == 0) {
              if ((c == '>') || (c == ';')) {
                nouvelle_sequence = false;
                string d;
                getline(ifs, d);
                ++ligne;
                colonne = 0;
                char_consummed = false;
                sb.setDescription(d);
              } else {
                parseError(f, ligne, colonne, c);
              }
            } else { // Le caractère n'est pas en début de ligne
              parseError(f, ligne, colonne, c);
            }
          }
        } else {
          if ((colonne == 0)
              && ((c == '>') || (c == ';'))) {
            // Nouvelle séquence
            if (!sb.getDescription().empty() || !sb.getSequence().empty()) {
              cerr << "On vient de terminer la séquence '" << sb.getDescription() << "'"
                   << " de taille " << sb.getSequence().length() << " :" << endl
                   << sb.getSequence() << endl;
            }
            nouvelle_sequence = true;
            sb.clear();
          } else {
            // Séquence en cours
            c = ifs.get();
            char_consummed = true;
            switch (c) {
            case ';':
              // Commentaire jusqu'à la fin de la ligne
              ifs.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
              ++ligne;
              colonne = 0;
              char_consummed = false;
              break;
            case 'a':
            case 'c':
            case 'g':
            case 't':
            case 'u':
              c = toupper(c);
              /* FALL THROUGH */
            case 'A':
            case 'C':
            case 'G':
            case 'T':
            case 'U':
              {
                string s = sb.getSequence();
                s += c;
                sb.setSequence(s);
              }
              break;
            case ' ':
            case '\t':
            case '\n':
              break;
            default:
              parseError(f, ligne, colonne, c);
            }
          }
        }

        if (char_consummed) {
          if (c == 10) { // 10 <=> '\n'
            ++ligne;
            colonne = 0;
          } else {
            ++colonne;
          }
        }
      }
    }
    if (!sb.getDescription().empty() || !sb.getSequence().empty()) {
      cerr << "On vient de terminer la séquence '" << sb.getDescription() << "'"
           << " de taille " << sb.getSequence().length() << " :" << endl
           << sb.getSequence() << endl;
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
