/*****************************************************************************
* Copyright 2024-2025 -- Alban Mancheron                                     *
*                                                                            *
* Author: Alban Mancheron <alban.mancheron@umontpellier.fr>                  *
*                                                                            *
******************************************************************************
*                                                                            *
* Ce logiciel est un programme informatique servant à illustrer les concepts *
* de DevOps vus dans le cadre de l'UE HAU803I.                               *
*                                                                            *
* Ce logiciel est régi par la licence CeCILL soumise au droit français et    *
* respectant les principes de diffusion des logiciels libres. Vous pouvez    *
* utiliser, modifier et/ou redistribuer ce programme sous les conditions     *
* de la licence CeCILL telle que diffusée par le CEA, le CNRS et l'INRIA     *
* sur le site "http://www.cecill.info".                                      *
*                                                                            *
* En contrepartie de l'accessibilité au code source et des droits de copie,  *
* de modification et de redistribution accordés par cette licence, il n'est  *
* offert aux utilisateurs qu'une garantie limitée.  Pour les mêmes raisons,  *
* seule une responsabilité restreinte pèse sur l'auteur du programme,  le    *
* titulaire des droits patrimoniaux et les concédants successifs.            *
*                                                                            *
* A cet égard  l'attention de l'utilisateur est attirée sur les risques      *
* associés au chargement,  à l'utilisation,  à la modification et/ou au      *
* développement et à la reproduction du logiciel par l'utilisateur étant     *
* donné sa spécificité de logiciel libre, qui peut le rendre complexe à      *
* manipuler et qui le réserve donc à des développeurs et des professionnels  *
* avertis possédant  des  connaissances  informatiques approfondies.  Les    *
* utilisateurs sont donc invités à charger  et  tester  l'adéquation  du     *
* logiciel à leurs besoins dans des conditions permettant d'assurer la       *
* sécurité de leurs systèmes et ou de leurs données et, plus généralement,   *
* à l'utiliser et l'exploiter dans les mêmes conditions de sécurité.         *
*                                                                            *
* Le fait que vous puissiez accéder à cet en-tête signifie que vous avez     *
* pris connaissance de la licence CeCILL, et que vous en avez accepté les    *
* termes.                                                                    *
*                                                                            *
*****************************************************************************/

#ifndef __SEQUENCE_BIOLOGIQUE_H__
#define __SEQUENCE_BIOLOGIQUE_H__

#include <string>

/**
 * Représentation d'une séquence biologique.
 */
class SequenceBiologique {

 public:

  /**
   * Type de séquences biologiques.
   */
  enum Type {
    UNKNOWN,       /**< Inconnu                             */
    DNA,           /**< Séquence d'ADN                      */
    EXTENDED_DNA,  /**< Séquence d'ADN avec alphabet étendu */
    RNA,           /**< Séquence d'ARN                      */
    AMINO_ACID     /**< séquence proteique (acides aminés)  */
  };

 private:

  /**
   * La description de la séquence biologique.
   */
  std::string _description;

  /**
   * La séquence moléculaire de la séquence biologique.
   */
  std::string _sequence;

  /**
   * La séquence qualité (score Phred) associée à chaque molécule.
   */
  std::string _quality;

  /**
   * Le type de séquence biologique.
   */
  Type _type;

 public:

  /**
   * Construit une séquence biologique avec une description, un
   * contenu moléculaire et un séquence qualité associée.
   *
   * \param d La description de la séquence.
   *
   * \param s La séquence biologique *stricto sensu*.
   *
   * \param q La séquence qualité le cas échéant.
   */
  SequenceBiologique(const std::string &d = "", const std::string &s = "", const std::string &q = "");

  /**
   * Remplace la description de l'instance par celle passée en
   * paramètre.
   *
   * \param d La nouvelle description associée à la séquence.
   */
  void setDescription(const std::string &d);

  /**
   * Renvoie la description de la séquence biologique.
   *
   * \return Renvoie la description associée à la séquence.
   */
  std::string getDescription() const;

  /**
   * Remplace la séquence moléculaire de l'instance par celle passée
   * en paramètre.
   *
   * \param s La nouvelle séquence biologique *stricto sensu* (la
   * séquence molculaire).
   */
  void setSequence(const std::string &s);

  /**
   * Renvoie la séquence moléculaire de la séquence biologique.
   *
   * \return Renvoie la séquence moléculaire.
   */
  std::string getSequence() const;

  /**
   * Remplace la séquence qualité de l'instance par celle passée
   * en paramètre.
   *
   * \param q La nouvelle séquence qualité.
   */
  void setQuality(const std::string &q);

  /**
   * Renvoie la probabilité d'erreur associée à la molécule à la
   * position donnée en paramètre.
   *
   * \param p La position de la molécule.
   *
   * \return Renvoie la séquence qualité.
   */
  double getProbabilityOfError(size_t p) const;

  /**
   * Remplace le type de la séquence biologique par celui passé en
   * paramètre.
   *
   * \param t Le type de séquence biologique.
   *
   * \return Cette méthode renvoie vrai si et seulement si le
   * changement a été correctement effecté.
   */
  bool setType(Type t);

  /**
   * Renvoie le type de la séquence la séquence biologique.
   *
   * \return Cette méthode Renvoie le type de séquence biologique.
   */
  Type getType() const;

  /**
   * Efface toutes les informations de la séquence biologique.
   */
  void clear();

  /**
   * Détermine si le caractère passé en paramètre correspond au type
   * de la séquence courante.
   *
   * \param c Le caractère à vérifier.
   *
   * \return Cette méthode renvoie vrai si le caractère est valide
   * selon le type de séquence.
   *
   * \see setType() et getType().
   */
  bool isValid(char c) const;

  /**
   * Détermine si le caractère passé en paramètre correspond au type
   * demandé.
   *
   * \param c Le caractère à vérifier.
   *
   * \param t LE type de séquence biologique.
   *
   * \return Cette méthode renvoie vrai si le caractère est valide
   * pour le type de séquence biologique indiqué.
   */
  static bool isValid(char c, Type t);

  /**
   * Détermine si le caractère passé en paramètre correspond à une
   * base désoxyribonucléique.
   *
   * Ceci est équivalent à l'appel de
   *
   *     isValid(c, SequenceBiologique::DNA)
   *
   * \param c Le caractère à vérifier.
   *
   * \return Cette méthode renvoie vrai si le caractère fourni
   * correspond à l'alphabet IUPAC de l'ADN de base.
   *
   * \see isValid()
   */
  static bool isDNA(char c);

  /**
   * Détermine si le caractère passé en paramètre correspond à une
   * base désoxyribonucléique en utilisant l'alphabet étendu.
   *
   * Ceci est équivalent à l'appel de
   *
   *     isValid(c, SequenceBiologique::EXTENDED_DNA)
   *
   * \param c Le caractère à vérifier.
   *
   * \return Cette méthode renvoie vrai si le caractère fourni
   * correspond à l'alphabet IUPAC de l'ADN étendu.
   *
   * \see isValid()
   */
  static bool isExtendedDNA(char c);

  /**
   * Détermine si le caractère passé en paramètre correspond à une
   * base ribonucléique.
   *
   * Ceci est équivalent à l'appel de
   *
   *     isValid(c, SequenceBiologique::RNA)
   *
   * \param c Le caractère à vérifier.
   *
   * \return Cette méthode renvoie vrai si le caractère fourni
   * correspond à l'alphabet IUPAC de l'ARN de base.
   *
   * \see isValid()
   */
  static bool isRNA(char c);

  /**
   * Détermine si le caractère passé en paramètre correspond à un des
   * 22 acides aminés connus.
   *
   * Ceci est équivalent à l'appel de
   *
   *     isValid(c, SequenceBiologique::AMINO_ACID)
   *
   * \param c Le caractère à vérifier.
   *
   * \return Cette méthode renvoie vrai si le caractère fourni
   * correspond à l'alphabet IUPAC des acides aminés.
   *
   * \see isValid()
   */
  static bool isAminoAcid(char c);

};

#endif

// Local Variables:
// mode: c++
// End:
