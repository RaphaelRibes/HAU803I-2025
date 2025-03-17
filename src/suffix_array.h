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

#ifndef __SUFFIX_ARRAY_H__
#define __SUFFIX_ARRAY_H__

#include <iostream>
#include <list>
#include <string>
#include <vector>

/**
 * Table des suffixes d'une séquence.
 */
class SuffixArray {

private:

  /**
   * La séquence indexée.
   */
  const std::string &_reference;

  /**
   * La table des suffixes
   */
  std::vector<size_t> _sa;

  /**
   * La table des plus longs préfixes communs
   */
  std::vector<size_t> _lcp;


  /**
   * Calcule la longueur du plus long préfixe commun entre deux
   * suffixes de la séquence de référence.
   *
   * \param p1 La position du premier suffixe.
   *
   * \param p2 La position du second suffixe.
   *
   * \return Cette méthode renvoie la longueur du plus long préfixe
   * entre les deux mots passés en paramètres.
   */
  size_t _longuestCommonPrefix(size_t p1, size_t p2) const;

  /**
   * Calcule la longueur du plus long préfixe commun entre deux mots.
   *
   * \param a Le premier mot.
   *
   * \param p La position de départ du suffixe dans la séquence de
   * référence.
   *
   * \return Cette méthode renvoie la longueur du plus long préfixe
   * entre les deux mots passés en paramètres
   */
  size_t _longuestCommonPrefix(const std::string &a, size_t p) const;

    /**
   * Calcule la longueur du plus long préfixe commun entre deux mots.
   *
   * \param a Le premier mot.
   *
   * \param b Le deuxième mot.
   *
   * \param i Le rang à partir duquel comparer (en supposant que les i
   * premières lettres de chaque mot sont identiques).
   *
   * \return Cette méthode renvoie la longueur du plus long préfixe
   * entre les deux mots passés en paramètres. La comparaison commence
   * au rang donné.
   */
  static size_t _longuestCommonPrefix(const std::string &a, const std::string &b, size_t i = 0);

  /**
   * Renvoie la position d'une occurrence du facteur donné dans la
   * table des suffixes entre les bornes spécifiées.
   *
   * \param f Le facteur à chercher.
   *
   * \param from La borne inférieure pour la recherche (incluse).
   *
   * \param to La borne supérieure pour la recherche (excluse).
   *
   * \return Cette méthode renvoie l'index d'une occurrence (la
   * première trouvée, mais pas nécessairement la première de la
   * table) du facteur dans a table des suffixes (en partant de 0) ou
   * -1 si le facteur n'est pas présent.
   */
  size_t _getAnOccurrence(const std::string &f, size_t from = 0, size_t to = (size_t) -1) const;

  /**
   * Renvoie la position de la première et de la dernière occurrence
   * du facteur donné dans la table des suffixes entre les bornes
   * spécifiées.
   *
   * \param f Le facteur à chercher.
   *
   * \param from La borne inférieure pour la recherche (incluse).
   *
   * \param to La borne supérieure pour la recherche (excluse).
   *
   * \return Cette méthode renvoie l'index de la première occurrence
   * du facteur ainsi que la position du premier facteur après la
   * dernière occurrence dans la table des suffixes (en partant de 0)
   * ou -1 si le facteur n'est pas présent.
   */
  std::pair<size_t, size_t> _getOccurrenceRange(const std::string &f, size_t from = 0, size_t to = (size_t) -1) const;

public:

  /**
   * Coinstruit la table des suffixes et la table des plus longs
   * préfixes communs de la séquence passée en paramètre.
   *
   * \param sequence La séquence à indexed.
   */
  SuffixArray(const std::string &sequence);

  /**
   * Affiche la table des suffixes et la table des plus longs préfixes
   * communs.
   *
   * \param os Le flux sur lequel afficher les tables (std::cout par
   * défaut).
   */
  void print(std::ostream &os = std::cout) const;

  /**
   * Cherche si le facteur donné existe.
   *
   * \param f Le facteur à chercher
   *
   * \return Cette méthode renvoie vrai si le facteur existe dans la
   * séquence indexée.
   */
  bool hasFactor(const std::string &f) const;

  /**
   * Donne le nombre d'occurrences du facteur donné dans la séquence
   * de référence.
   *
   * \param f Le facteur à chercher
   *
   * \return Cette méthode renvoie le nombre d'occurrences du facteur
   * dans la séquence de référence.
   */
  size_t nbOccurrences(const std::string &f) const;

  /**
   * Cherche les positions du facteur donné dans la séquence de référence.
   *
   * \param f Le facteur à chercher
   *
   * \return Cette méthode renvoie la liste des positions (à partir de
   * 0) du facteur dans la séquence de référence.
   */
  std::list<size_t> factorPositions(const std::string &f) const;

  /**
   * Récupère un préfixe du suffixe au rang p.
   *
   * \param p Le rang du suffixe dans l'ordre lexicographique.
   *
   * \param n La taille du facteur à renvoyer.
   *
   * \return Cette méthode renvoie le préfixe de longueur n du suffixe
   * au rang p dans la table lexicographique.
   */
  std::string getFactor(size_t p, size_t n = (size_t) -1) const;

};

#endif

// Local Variables:
// mode: c++
// End:
