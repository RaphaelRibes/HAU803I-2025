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

static size_t _getOctet(size_t pos) {
  return pos / 4;
}

static size_t _getPositionInOctet(size_t pos) {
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
  _data(NULL),
  _capacity(0),
  _n(0) {
  if (!sequence.empty()) {
    _n = sequence.length();
    _capacity = _getOctet(_n - 1) + 1;
    _data = new uint8_t[_capacity];
    for (size_t i = 0; i < _n; ++i) {
      set(i, sequence[i]);
    }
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
}

size_t EncodedSequence::length() const {
  return _n;
}

void EncodedSequence::set(size_t p, char nucl) {
}

void EncodedSequence::push_back(char nucl) {
}

