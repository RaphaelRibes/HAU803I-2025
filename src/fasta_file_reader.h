#ifndef __FASTA_FILE_READER_H__
#define __FASTA_FILE_READER_H__

#include "file_reader.h"

/*
 * Classe dédiée à la lecture de fichiers au format Fasta.
 */
class FastaFileReader: public FileReader {

protected:

  /*
   * Renvoie vrai si le caractère passé en paramètre est un caractère
   * de début de nouvelle séquence (donc ';' ou '>').
   */
  virtual bool _isSequenceStart(char c);

  /*
   * Renvoie vrai si le caractère passé en paramètre est un caractère
   * marquant la fin de la séquence courante (c'est la cas si on est à
   * la fin du fichier), donc un début de nouvelle séquence.
   */
  virtual bool _isSequenceEnd(char c);

  /*
   * Lit la séquence qualité, donc ici ne fait rien.
   */
  virtual void _parseQuality();

public:

  /*
   * Construit un lecteur de fichier contenant des séquences
   * biologiques au format fasta.
   */
  FastaFileReader();

  /*
   * Construit un lecteur de fichier contenant des séquences
   * biologiques au format fasta.
   *
   * Le paramètre fourni en entrée est le nom du fichier à analyser.
   */
  FastaFileReader(const std::string &filename);

  /*
   * Renvoie le format du fichier en cours de lecture.
   */
  virtual Format getFormat();

};

#endif

// Local Variables:
// mode: c++
// End:
