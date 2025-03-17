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

#include "sequence_biologique.h"

#include <cmath>
#include <iostream>

using namespace std;

/// Fonctions "cachées"

bool _checkType(const string &s, SequenceBiologique::Type t) {
  bool valid_type = true;
  if (t != SequenceBiologique::UNKNOWN) {
    size_t n = s.length();
    size_t i = 0;
    while (valid_type && (i < n)) {
      valid_type = SequenceBiologique::isValid(s[i], t);
      ++i;
    }
  }
  return valid_type;
}

SequenceBiologique::Type _detectType(const string &s) {
  SequenceBiologique::Type t = SequenceBiologique::UNKNOWN;
  if (!s.empty()) {
    if (_checkType(s, SequenceBiologique::DNA)) {
      t = SequenceBiologique::DNA;
    } else {
      if (_checkType(s, SequenceBiologique::RNA)) {
        t = SequenceBiologique::RNA;
      } else {
        if (_checkType(s, SequenceBiologique::AMINO_ACID)) {
          t = SequenceBiologique::AMINO_ACID;
        }
      }
    }
  }
  return t;
}


/// Fin des fonctions cachées

SequenceBiologique::SequenceBiologique(const string &d, const string &s, const string &q):
  _description(d),
  _sequence(s),
  _quality(q),
  _type(_detectType(_sequence))
{}

void SequenceBiologique::setDescription(const string &d) {
  _description = d;
}

string SequenceBiologique::getDescription() const {
  return _description;
}

void SequenceBiologique::setSequence(const string &s) {
  _sequence = s;
  if ((_type == UNKNOWN) || !_checkType(s, _type)) {
    _type = _detectType(_sequence);
  }
}

string SequenceBiologique::getSequence() const {
  return _sequence;
}

void SequenceBiologique::setQuality(const string &q) {
  _quality = q;
}

double SequenceBiologique::getProbabilityOfError(size_t p) const {
  double score = 0.0;
  if (p >= _quality.length()) {
    cerr << "Il n'y a pas de score qualité associé à la position " << p
         << " de la séquence." << endl;
  } else {
    score = (_quality[p] - 33);
    score /= -10;
    score = pow(10.0, score);
  }
  return score;
}

bool SequenceBiologique::setType(SequenceBiologique::Type t) {
  bool ok = true;
  if (_checkType(_sequence, t)) {
    _type = t;
  } else {
    ok = false;
    cerr << "La séquence '" << _description << " n'est pas une séquence ";
    switch (t) {
    case DNA:
      cerr << "d'ADN"; break;
    case EXTENDED_DNA:
      cerr << "d'ADN (alphabet étendu)"; break;
    case RNA:
      cerr << "d'ARN"; break;
    case AMINO_ACID:
      cerr << "d'acides aminés"; break;
    case UNKNOWN:
      cerr << "de type inconnu"; break;
    }
    cerr << "." << endl;
  }
  return ok;
}

SequenceBiologique::Type SequenceBiologique::getType() const {
  return _type;
}

void SequenceBiologique::clear() {
  _description = "";
  _sequence = "";
  _quality = "";
  _type = _detectType(_sequence);
}

bool SequenceBiologique::isValid(char c) const {
  return isValid(c, _type);
}

bool SequenceBiologique::isValid(char c, SequenceBiologique::Type t) {
  bool res;
  switch (t) {
  case DNA:
    res = isDNA(c);
    break;
  case EXTENDED_DNA:
    res = isExtendedDNA(c);
    break;
  case RNA:
    res = isRNA(c);
    break;
  case AMINO_ACID:
    res = isAminoAcid(c);
    break;
  default:
    res = true;
    break;
  }
  return res;
}

bool SequenceBiologique::isDNA(char c) {
  c = toupper(c);
  return ((c == 'A') || (c == 'C') ||(c == 'G') ||(c == 'T'));
}

bool SequenceBiologique::isExtendedDNA(char c) {
  c = toupper(c);
  return (// A[denine], C[ytosine], G[uanine], T[hymine]
          (c == 'A') || (c == 'C') ||(c == 'G') ||(c == 'T')
          // [pu]R[ines] (A et G), [p]Y[rimidines] (C et T)
          || (c == 'R') || (c == 'Y')
          // Liaisons faibles (W[eak] ; A et T), Liaisons fortes (S[trong] ; C et G)
          || (c == 'W') || (c == 'S')
          // Cétones (K[eto] ; G et T), [a]M[ine] (A et C)
          || (c == 'K') || (c == 'M')
          // Tout sauf A (donc B), tout sauf C (donc D), tout sauf G (donc H),
          // tout sauf T (pas U parce que c'est l'U[racile], donc V).
          || (c == 'B') || (c == 'D') || (c == 'H') || (c == 'V')
          // Tous ([a]N[y])
          || (c == 'N')
          // Aucun
          || (c == '-') || (c == '.'));
}

bool SequenceBiologique::isRNA(char c) {
  c = toupper(c);
  return ((c == 'A') || (c == 'C') ||(c == 'G') ||(c == 'U'));
}

bool SequenceBiologique::isAminoAcid(char c) {
  c = toupper(c);
  return ((c == 'A') || (c == 'C') || (c == 'D') || (c == 'E') ||
          (c == 'F') || (c == 'G') || (c == 'H') || (c == 'I') ||
          (c == 'K') || (c == 'L') || (c == 'M') || (c == 'N') ||
          (c == 'O') || (c == 'P') || (c == 'Q') || (c == 'R') ||
          (c == 'S') || (c == 'T') || (c == 'U') || (c == 'V') ||
          (c == 'W') || (c == 'Y'));
}
