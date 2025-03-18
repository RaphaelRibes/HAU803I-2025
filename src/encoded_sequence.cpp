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

#include "encoded_sequence.h"

#include <cstdlib>

using namespace std;

static size_t _getByte(size_t pos) {
  return pos / 4;
}

static size_t _getPositionInByte(size_t pos) {
  return pos % 4;
}

uint8_t EncodedSequence::_charToNucleotide(char nucl) {
  return (((nucl == 'a') || (nucl == 'A'))
          ? 0
          :(((nucl == 'c') || (nucl == 'C'))
            ? 1
            : (((nucl == 'g') || (nucl == 'G'))
               ? 2
               : (((nucl == 't') || (nucl == 'T') || (nucl == 'u') || (nucl == 'U'))
                  ? 3
                  : random() % 4))));
}

char EncodedSequence::_nucleotideToChar(uint8_t nucl) {
  return ((nucl == 0)
          ? 'A'
          :((nucl == 1)
            ? 'C'
            :((nucl == 2)
              ? 'G'
              :((nucl == 3)
                ? 'T'
                : 'N'))));
}

EncodedSequence::EncodedSequence(const std::string &sequence):
  _n(sequence.length()),
  _capacity(_n ? _getByte(_n - 1) + 1 : 0),
  _data(new uint8_t[_capacity]) {
  for (size_t i = 0; i < _n; ++i) {
    set(i, sequence[i]);
  }
}

void EncodedSequence::print(std::ostream &os) const {
  for (size_t i = 0; i < _n; ++i) {
    os << at(i);
  }
}

bool EncodedSequence::empty() const {
  return _n == 0;
}

char EncodedSequence::at(size_t p) const {
  if (p >= _n) return '\0';
  /*
   * Pour rappel, un octet 'b7 b6 b5 b4 b3 b2 b1 b0' est utilisé pour coder 4 nucléotides:
   * - Le nucléotide à la position 0 est représenté par les bits 'b7 b6' ;
   * - Le nucléotide à la position 1 est représenté par les bits 'b5 b4' ;
   * - Le nucléotide à la position 2 est représenté par les bits 'b3 b2' ;
   * - Le nucléotide à la position 3 est représenté par les bits 'b1 b0'.
   */

  size_t num_byte = _getByte(p); // L'indice de l'octet concerné par la position p
  uint8_t byte = _data[num_byte]; // L'octet à lire (ce n'est pas nécessiare mais cela rend le code plus lisible).

  size_t pos_in_byte = _getPositionInByte(p); // La position dans l'octet de la position p

  /*
   * Pour accéder aux bits à lire il faut donc appliquer un décalage
   * de bits vers la droite de deux fois le complément à 3 de la
   * position.
   */
  size_t shift = (2 * (3 - pos_in_byte)); // Le décalage à appliquer pour positionner les deux bits à droite

  return (byte >> shift) & 3; // On masque l'octet pour isoler les deux dernier bits (car 3 se code 00000011 en binaire sur un octet)
}

size_t EncodedSequence::length() const {
  return _n;
}

void EncodedSequence::set(size_t p, char nucl) {
}

void EncodedSequence::push_back(char nucl) {
}

