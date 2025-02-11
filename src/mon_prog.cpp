#include <iostream>

#include "sequence_biologique.h"
#include "file_reader.h"
#include "fasta_file_reader.h"

using namespace std;

void usage(const string &progname) {
  cerr << "Usage: " << progname
       << " <fichier> [ <fichier> ...]"
       << endl;
}

void processSequence(SequenceBiologique &sb) {
  cout << "On dispose de la séquence '" << sb.getDescription() << "'"
       << " de taille " << sb.getSequence().length() << " :" << endl
       << sb.getSequence() << endl;
}

int main(int argc, char *argv[]) {

  if (argc <= 1) {
    usage(argv[0]);
    return 1;
  }

  FastaFileReader reader;
  for (int i = 1; i < argc; ++i) {
    cout << "Ouverture du fichier '" << argv[i] << "'" << endl;
    reader.open(argv[i]);
    reader.setSequenceType(SequenceBiologique::EXTENDED_DNA);
    cout << "=> Fichier '" << reader.getFilename() << "' ouvert" << endl;
    while (reader.nextSequence()) {
      SequenceBiologique &sb = reader.getCurrentSequence();
      processSequence(sb);
    }
    cout << "Fermeture du fichier '" << reader.getFilename() << "'" << endl
         << "==================================================" << endl;
  }

  cout << "That's All, Folks" << endl;
  return 0;
}
