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

#ifndef __ENCODED_SEQUENCE_H__
#define __ENCODED_SEQUENCE_H__

#include <iostream>
#include <string>
#include <cstdint>

/**
 * Représentation encodée sur deux bits d'une séquence d'ADN.
 */
class EncodedSequence {

private:

  /**
   * Nombre de nucléotides de la séquence.
   */
  size_t _n;

  /**
   * Capacité (taille) du tableau d'octet contenant la séquence
   * encodée.
   */
  size_t _capacity;

  /**
   * Tableau d'octets contenant la séquence encodée.
   */
  uint8_t *_data;

  /**
   * Conversion d'un nucléotide passé sous forme de caractère en valeur binaire.
   *
   * \note Il est conseillé en production d'initialiser la graine du
   * générateur de nombre pseudo-aléatoires avec la foncton \c
   * srandom() de la librairie \c cstdint.
   *
   * \param nucl Le nucléotide à convertir (accepte les majuscules et
   * les minuscules).
   *
   * \return Cette méthode renvoie la représentation binaire du
   * nucléotide passé en paramètre. Si le nucléotide passé en
   * paramètre n'est pas valide (seuls A, C, G, T/U sont considérés
   * comme valides) alors une valeur aléatoire est générée.
   */
  static uint8_t _charToNucleotide(char nucl);

  /**
   * Conversion d'un nucléotide passé sous sa forme binaire en
   * caractère ASCII.
   *
   * \param nucl Le nucléotide à convertir.
   *
   * \return Cette méthode renvoie le caractère correspondant au
   * nucléotide passé en paramètre. Si le nucléotide passé en
   * paramètre n'est pas valide (seules les valeurs allant de 0 à 3
   * sont reconnues) alors la=e caractère 'N' est renvoyé.
   */
  static char _nucleotideToChar(uint8_t nucl);
  
public:

  /**
   * Construit une séquence encodée à partir d'une chaîne.
   *
   * \param sequence La séquence à encoder.
   */
  EncodedSequence(const std::string &sequence = "");

  /**
   * Construit une séquence encodée à partir d'une séquence encodée.
   *
   * \param es La séquence encodée à copier.
   */
  EncodedSequence(const EncodedSequence &es);

  /**
   * Destructeur de l'instance courante.
   */
  ~EncodedSequence();

  /**
   * Affecte une séquence encodée dans la séquence encodée courante.
   *
   * \param es La séquence encodée à affecter.
   *
   * \return Renvoie la séquence courante modifiée.
   */
  EncodedSequence &operator=(const EncodedSequence &es);

  /**
   * Affiche la séquence encodée.
   *
   * \param os Le flux sur lequel afficher la séquence (std::cout par
   * défaut).
   */
  void print(std::ostream &os = std::cout) const;

  /**
   * Renvoie vrai si la séquence est vide.
   *
   * \return Cette méthode renvoie vrai si la séquence est vide et
   * faux sinon.
   */
  bool empty() const;

  /**
   * Renvoie le caractère à la position donnée.
   *
   * \param p La position
   *
   * \return retourne le caractère ASCII correspondant à la position
   * demandée. Renvoie le caractère nul si la position n'est pas
   * définie.
   */
  char at(size_t p) const;

  /**
   * Renvoie le caractère à la position donnée.
   *
   * \note Cette méthode est un raccourci de la méthode at().
   *
   * \param p La position
   *
   * \return retourne le caractère ASCII correspondant à la position
   * demandée. Renvoie le caractère nul si la position n'est pas
   * définie.
   */
  char operator[](size_t p) const;

  /**
   * Renvoie la longueur de la séquence courante.
   *
   * \return Cette méthode renvoie la longueur de la séquence
   * courante.
   */
  size_t length() const;

  /**
   * Positionne le caractère donné à la position donnée.
   *
   * \param p La positon à modifier.
   *
   * \param nucl Le nucléotide à positionner. 
   */
  void set(size_t p, char nucl);

  /**
   * Ajoute le nucléotide à la fin de la séquence.
   *
   * \note Si le tableau d'octets représentant la séquence est
   * complétement rempli avant l'ajout du nucléotide, alors un nouveau
   * tableau sera alloué (du double de la taille actuelle ou de 1
   * octet si le tableau est vide) pour représenter la séquence et les
   * valeurs de l'ancien tableau d'octets y seront recopiées. Il est
   * donc judicieux de réserver suffisament d'espace plutôt que de
   * délaisser la gestion de la mémoire à l'instance (pour des raisons
   * de performances).
   *
   * \param nucl Le nucléotide à ajouter.
   */
  void push_back(char nucl);

  /**
   * Réserve suffisament de place pour stocker le nombre demandé de
   * nucléotides.
   *
   * Si la capacité actuelle est supérieure ou égale à la réserve
   * demandée, il ne se passe rien.
   *
   * \param n Le nombre de nucléotides qui peuvent être ajoutés avec
   * la méthode push_back() sans avoir besoin d'allouer de la mémoire
   * supplémentaire.
   *
   * \see capacity()
   */
  void reserve(size_t n);

  /**
   * Renvoie la capacité de stockage en nombre de nucléotides.
   *
   * \return Cette méthode renvoie le nombre de nucléotides que le
   * tableau d'octet est capable de représenter.
   *
   * \see reserve()
   */
  size_t capacity() const;

  /**
   * Renvoie le premier nucléotide de la séquence.
   *
   * \return Cette méthode renvoie le premier nucléotide de la séquence
   * ou le caractère nul si la séquence est vide.
   */
  char front() const;

  /**
   * Renvoie le dernier nucléotide de la séquence.
   *
   * \return Cette méthode renvoie le dernier nucléotide de la séquence
   * ou le caractère nul si la séquence est vide.
   */
  char back() const;

};

std::ostream &operator<<(std::ostream &os, const EncodedSequence &es);

#endif

// Local Variables:
// mode: c++
// End:
