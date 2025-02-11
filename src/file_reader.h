#ifndef __FILE_READER_H__
#define __FILE_READER_H__

#include <fstream>
#include <string>

#include "sequence_biologique.h"

/*
 * Classe abstraite facilitant la lecture des fichiers de séquences
 * biologiques.
 */
class FileReader {

public:

  /*
   * Les différents formats (gérés par les classes filles).
   */
  enum Format {
    UNKNOWN, /* Format de fichier inconnu. */
    FASTA,   /* Fichier au format Fasta.   */
    FASTQ    /* Fichier au format Fastq.   */
  };

private:

  /*
   * La séquence biologique courante.
   */
  SequenceBiologique _sb;

  /*
   * Le nom du fichier en cours de lecture (vide si aucun fichier).
   */
  std::string _filename;

  /*
   * Le flux de lecture du fichier.
   */
  std::ifstream _ifs;

  /*
   * Le numéro de la ligne en cours de lecture (à partir de 0)
   */
  size_t _line;

  /*
   * Le numéro de la colonne en cours de lecture (à partir de 0)
   */
  size_t _column;

  /*
   * Affiche un message d'erreur lié à la lecture du caractère passé
   * en paramètre.
   */
  void _parseError(char c);

protected:

  /*
   * Renvoie vrai si le caractère passé en paramètre est un caractère
   * de début de nouvelle séquence.
   *
   * Cette méthode doit être surchargée par toute classe fille.
   */
  virtual bool _isSequenceStart(char c) = 0;

  /*
   * Renvoie vrai si le caractère passé en paramètre est un caractère
   * marquant la fin de la séquence courante (c'est la cas si on est à
   * la fin du fichier).
   *
   * Cette méthode doit être surchargée par toute classe fille.
   */
  virtual bool _isSequenceEnd(char c) = 0;

  /*
   * Lit la séquence qualité.
   *
   * Cette méthode doit être surchargée par toute classe fille.
   */
  virtual void _parseQuality() = 0;

public:

  /*
   * Construit un lecteur de fichier contenant des séquences
   * biologiques.
   */
  FileReader();

  /*
   * Construit un lecteur de fichier contenant des séquences
   * biologiques.
   *
   * Le paramètre fourni en entrée est le nom du fichier à analyser.
   */
  FileReader(const std::string &filename);

  /*
   * Ouvre le fichier dont le nom est passé en paramètre.
   *
   * Si un fichier était préalablement ouvert, alors celui-ci sera
   * d'abord fermé.
   */
  void open(const std::string &filename);

  /*
   * Ferme le fichier courant (et vide la séquence biologique en cours
   * de lecture le cas échéant).
   */
  void close();

  /*
   * Renvoie le nom du fichier en cours de lecture (ou la chaîne vide
   * si aucun fichier n'est ouvert).
   */
  std::string getFilename();

  /*
   * Renvoie le numéro de la ligne en cours de lecture dans le fichier
   * (en commençant à la ligne 1).
   *
   * Cette méthode renvoit 0 si aucun fichier n'est ouvert.
   */
  size_t getLine();

  /*
   * Renvoie le numéro de la colonne en cours de lecture dans le fichier
   * (en commençant à la colonne 1).
   *
   * Cette méthode renvoit 0 si aucun fichier n'est ouvert.
   */
  size_t getColumn();

  /*
   * Renvoie le format du fichier en cours de lecture (UNKNOWN) sauf
   * si celle-ci a été surchargée par la classe fille.
   */
  virtual Format getFormat();

  /*
   * Spécifie le type de la séquence courante et des prochaines
   * séquences du fichier.
   *
   * Cette opération sera sans effet si la séquence courante n'est pas
   * au format demandé. Le cas échéant, une solution est d'invoquer la
   * méthode clearCurrentSequence() au préalable (dans ce cas, le
   * changement de type sera effectif pour la prochaine séquence lue).
   *
   * La méthode renvoie vrai si et seulement si le changement de type
   * a correctement été effectué.
   */
  bool setSequenceType(SequenceBiologique::Type t);

  /*
   * Efface la séquence courante de la mémoire. Cela permet notamment
   * de changer le type de séquence lue en cours de fichier.
   */
  void clearCurrentSequence();

  /*
   * Charge la prochaine séquence en mémoire.
   *
   * Renvoie vrai si et seulement si la séquence est correctement
   * chargée (donc si elle existe).
   */
  bool nextSequence();

  /*
   * Renvoie la séquence précédemment chargée (ou la séquence vide si
   * aucune séquence n'a été chargée).
   */
  SequenceBiologique getCurrentSequence();

  /*
   * Récupère le premier caractère visible du fichier passé en paramètre.
   *
   * Si le caractère n'est pas en début de ligne ou si le fichier ne
   * peut-être ouvert, alors le caractère nul est retourné.
   */
  static char getFirstVisibleChar(const std::string &filename);

};

#endif

// Local Variables:
// mode: c++
// End:
