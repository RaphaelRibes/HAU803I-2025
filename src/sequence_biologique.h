#ifndef __SEQUENCE_BIOLOGIQUE_H__
#define __SEQUENCE_BIOLOGIQUE_H__

#include <string>

/*
 * Représentation d'une séquence biologique.
 */
class SequenceBiologique {

 public:

  /*
   * Type de séquences biologiques.
   */
  enum Type {
    UNKNOWN,       /* Inconnu                             */
    DNA,           /* Séquence d'ADN                      */
    EXTENDED_DNA,  /* Séquence d'ADN avec alphabet étendu */
    RNA,           /* Séquence d'ARN                      */
    AMINO_ACID     /* séquence proteique (acides aminés)  */
  };

 private:

  /*
   * La description de la séquence biologique.
   */
  std::string _description;

  /*
   * La séquence moléculaire de la séquence biologique.
   */
  std::string _sequence;

  /*
   * La séquence qualité (score Phred) associée à chaque molécule.
   */
  std::string _quality;

  /*
   * Le type de séquence biologique.
   */
  Type _type;

 public:

  /*
   * Construit une séquence biologique vide (pas de description, pas
   * de molécule et donc pas séquence qualité associée).
   */
  SequenceBiologique();

  /*
   * Construit une séquence biologique vide avec une description (pas
   * de molécule et donc pas séquence qualité associée).
   */
  SequenceBiologique(const std::string &d);

  /*
   * Construit une séquence biologique avec une description et un
   * contenu moléculaire (pas de séquence qualité associée).
   */
  SequenceBiologique(const std::string &d, const std::string &s);

  /*
   * Construit une séquence biologique avec une description, un
   * contenu moléculaire et un séquence qualité associée.
   */
  SequenceBiologique(const std::string &d, const std::string &s, const std::string &q);

  /*
   * Remplace la description de l'instance par celle passée en
   * paramètre.
   */
  void setDescription(const std::string &d);

  /*
   * Renvoie la description de la séquence biologique.
   */
  std::string getDescription();

  /*
   * Remplace la séquence moléculaire de l'instance par celle passée
   * en paramètre.
   */
  void setSequence(const std::string &s);

  /*
   * Renvoie la séquence moléculaire de la séquence biologique.
   */
  std::string getSequence();

  /*
   * Remplace la séquence qualité de l'instance par celle passée
   * en paramètre.
   */
  void setQuality(const std::string &q);

  /*
   * Renvoie la probabilité d'erreur associée à la molécule à la
   * position donnée en paramètre.
   */
  double getProbabilityOfError(size_t p);

  /*
   * Remplace le type de la séquence biologique par celui passé en
   * paramètre.
   *
   * Cette méthode renvoie vrai si et seulement si le changement a été
   * correctement effecté.
   */
  bool setType(Type t);

  /*
   * Renvoie le type de la séquence la séquence biologique.
   */
  Type getType();

  /*
   * Efface toutes les informations de la séquence biologique.
   */
  void clear();

  /*
   * Détermine si le caractère passé en paramètre correspond au type
   * de la séquence courante.
   */
  bool isValid(char c);

  /*
   * Détermine si le caractère passé en paramètre correspond au type
   * demandé.
   */
  static bool isValid(char c, Type t);

  /*
   * Détermine si le caractère passé en paramètre correspond à une
   * base désoxyribonucléique.
   *
   * Ceci est équivalent à l'appel de
   *
   *     isValid(c, SequenceBiologique::DNA)
   */
  static bool isDNA(char c);

  /*
   * Détermine si le caractère passé en paramètre correspond à une
   * base désoxyribonucléique en utilisant l'alphabet étendu.
   *
   * Ceci est équivalent à l'appel de
   *
   *     isValid(c, SequenceBiologique::EXTENDED_DNA)
   */
  static bool isExtendedDNA(char c);

  /*
   * Détermine si le caractère passé en paramètre correspond à une
   * base ribonucléique.
   *
   * Ceci est équivalent à l'appel de
   *
   *     isValid(c, SequenceBiologique::RNA)
   */
  static bool isRNA(char c);

  /*
   * Détermine si le caractère passé en paramètre correspond à un des
   * 22 acides aminés connus.
   *
   * Ceci est équivalent à l'appel de
   *
   *     isValid(c, SequenceBiologique::AMINO_ACID)
   */
  static bool isAminoAcid(char c);

};

#endif

// Local Variables:
// mode: c++
// End:
