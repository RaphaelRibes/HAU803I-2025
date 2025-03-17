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

#ifndef __FILE_READER_H__
#define __FILE_READER_H__

#include <fstream>
#include <string>

#include "sequence_biologique.h"

/**
 * Classe abstraite facilitant la lecture des fichiers de séquences
 * biologiques.
 */
class FileReader {

public:

  /**
   * Les différents formats (gérés par les classes filles).
   */
  enum Format {
    UNKNOWN, /**< Format de fichier inconnu. */
    FASTA,   /**< Fichier au format Fasta.   */
    FASTQ    /**< Fichier au format Fastq.   */
  };

private:

  /**
   * La séquence biologique courante.
   */
  SequenceBiologique _sb;

  /**
   * Le nom du fichier en cours de lecture (vide si aucun fichier).
   */
  std::string _filename;

  /**
   * Le flux de lecture du fichier.
   */
  std::ifstream _ifs;

  /**
   * Le numéro de la ligne en cours de lecture (à partir de 0)
   */
  size_t _line;

  /**
   * Le numéro de la colonne en cours de lecture (à partir de 0)
   */
  size_t _column;

  /**
   * Affiche un message d'erreur lié à la lecture du caractère passé
   * en paramètre.
   *
   * \param c Le caractère qui a posé problème.
   */
  void _parseError(char c);

protected:

  /**
   * Renvoie vrai si le caractère passé en paramètre est un caractère
   * de début de nouvelle séquence.
   *
   * \note Cette méthode doit être surchargée par toute classe fille.
   *
   * \param c Le caractère à tester.
   *
   * \return Retourne vrai si le caractère correspond au caractère de
   * début de nouvelle séquence.
   */
  virtual bool _isSequenceStart(char c) const = 0;

  /**
   * Renvoie vrai si le caractère passé en paramètre est un caractère
   * marquant la fin de la séquence courante (c'est la cas si on est à
   * la fin du fichier).
   *
   * \note Cette méthode doit être surchargée par toute classe fille.
   *
   * \param c Le caractère à tester.
   *
   * \return Retourne vrai si le caractère correspond au caractère de
   * fin de nouvelle séquence.
   */
  virtual bool _isSequenceEnd(char c) const = 0;

  /**
   * Lit la séquence qualité.
   *
   * \note Cette méthode doit être surchargée par toute classe fille.
   */
  virtual void _parseQuality() = 0;

public:

  /**
   * Construit un lecteur de fichier contenant des séquences
   * biologiques.
   *
   * \param filename Le nom du fichier à analyser
   * (s'il existe).
   */
  FileReader(const std::string &filename = "");

  /**
   * Ouvre le fichier dont le nom est passé en paramètre.
   *
   * Si un fichier était préalablement ouvert, alors celui-ci sera
   * d'abord fermé.
   *
   * \param filename Le nom du fichier à analyser
   * (s'il existe).
   */
  void open(const std::string &filename);

  /**
   * Ferme le fichier courant (et vide la séquence biologique en cours
   * de lecture le cas échéant).
   */
  void close();

  /**
   * Renvoie le nom du fichier en cours de lecture.
   *
   * \return Renvoie le nom du fichier en cours de lecture (ou la chaîne vide
   * si aucun fichier n'est ouvert).
   */
  std::string getFilename() const;

  /**
   * Renvoie le numéro de la ligne en cours de lecture dans le
   * fichier.
   *
   * \return Renvoie le numéro de la ligne en cours de lecture dans le
   * fichier en commençant à la ligne 1. Cette méthode renvoit 0 si
   * aucun fichier n'est ouvert.
   */
  size_t getLine() const;

  /**
   * Renvoie le numéro de la colonne en cours de lecture dans le
   * fichier.
   *
   * \return Renvoie le numéro de la colonne en cours de lecture dans
   * le fichier (en commençant à la colonne 1). Cette méthode renvoit
   * 0 si aucun fichier n'est ouvert.
   */
  size_t getColumn() const;

  /**
   * Renvoie le format du fichier en cours de lecture.
   *
   * \return Renvoie la valeur UNKNOWN sauf si celle-ci a été
   * surchargée par la classe fille.
   */
  virtual Format getFormat() const;

  /**
   * Spécifie le type de la séquence courante et des prochaines
   * séquences du fichier.
   *
   * Cette opération sera sans effet si la séquence courante n'est pas
   * au format demandé. Le cas échéant, une solution est d'invoquer la
   * méthode clearCurrentSequence() au préalable (dans ce cas, le
   * changement de type sera effectif pour la prochaine séquence lue).
   *
   * \param t Le type de séquence attendu.
   *
   * \return La méthode renvoie vrai si et seulement si le changement
   * de type a correctement été effectué.
   */
  bool setSequenceType(SequenceBiologique::Type t);

  /**
   * Efface la séquence courante de la mémoire. Cela permet notamment
   * de changer le type de séquence lue en cours de fichier.
   */
  void clearCurrentSequence();

  /**
   * Charge la prochaine séquence en mémoire.
   *
   * \return Renvoie vrai si et seulement si la séquence est
   * correctement chargée (donc si elle existe).
   */
  bool nextSequence();

  /**
   * Renvoie la séquence précédemment chargée.
   *
   * \return Renvoie la séquence précédemment chargée ou la séquence
   * vide si aucune séquence n'a été chargée.
   */
  SequenceBiologique getCurrentSequence() const;

  /**
   * Récupère le premier caractère visible du fichier passé en paramètre.
   *
   * Si le caractère n'est pas en début de ligne ou si le fichier ne
   * peut-être ouvert, alors le caractère nul est retourné.
   *
   * \param filename Le nom du fichier à examiner.
   *
   * \return Renvoie le premier caractère visible du fichier.
   */
  static char getFirstVisibleChar(const std::string &filename);

};

#endif

// Local Variables:
// mode: c++
// End:
