#include "sequence_biologique.h"

#include <cmath>
#include <iostream>

using namespace std;

/// Fonctions "cachées"

bool _isDNA(char c) {
  c = toupper(c);
  return ((c == 'A') || (c == 'C') ||(c == 'G') ||(c == 'T'));
}

bool _isExtendedDNA(char c) {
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

bool _isRNA(char c) {
  c = toupper(c);
  return ((c == 'A') || (c == 'C') ||(c == 'G') ||(c == 'U'));
}

bool _isAminoAcid(char c) {
  c = toupper(c);
  return ((c == 'A') || (c == 'C') || (c == 'D') || (c == 'E') ||
          (c == 'F') || (c == 'G') || (c == 'H') || (c == 'I') ||
          (c == 'K') || (c == 'L') || (c == 'M') || (c == 'N') ||
          (c == 'O') || (c == 'P') || (c == 'Q') || (c == 'R') ||
          (c == 'S') || (c == 'T') || (c == 'U') || (c == 'V') ||
          (c == 'W') || (c == 'Y'));
}

bool _checkType(string s, SequenceBiologique::Type t) {
  bool valid_type = true;
  if (t != SequenceBiologique::UNKNOWN) {
    size_t n = s.length();
    size_t i = 0;
    while (valid_type && (i < n)) {
      switch (t) {
      case SequenceBiologique::DNA:
        valid_type = _isExtendedDNA(s[i]);
        break;
      case SequenceBiologique::EXTENDED_DNA:
        valid_type = _isExtendedDNA(s[i]);
        break;
      case SequenceBiologique::RNA:
        valid_type = _isRNA(s[i]);
        break;
      case SequenceBiologique::AMINO_ACID:
        valid_type = _isAminoAcid(s[i]);
        break;
      default:
        valid_type = false;
      }
      ++i;
    }
  }
  return valid_type;
}

SequenceBiologique::Type _detectType(string s) {
  SequenceBiologique::Type t = SequenceBiologique::UNKNOWN;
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
  return t;
}


/// Fin des fonctions cachées


SequenceBiologique::SequenceBiologique() {
  _description = "";
  _sequence = "";
  _quality = "";
  _type = _detectType(_sequence);
}

SequenceBiologique::SequenceBiologique(string d) {
  _description = d;
  _sequence = "";
  _quality = "";
  _type = _detectType(_sequence);
}

SequenceBiologique::SequenceBiologique(string d, string s) {
  _description = d;
  _sequence = s;
  _quality = "";
  _type = _detectType(_sequence);
}

SequenceBiologique::SequenceBiologique(string d, string s, string q) {
  _description = d;
  _sequence = s;
  _quality = q;
  _type = _detectType(_sequence);
}

void SequenceBiologique::setDescription(string d) {
  _description = d;
}

string SequenceBiologique::getDescription() {
  return _description;
}

void SequenceBiologique::setSequence(string s) {
  _sequence = s;
  if ((_type == UNKNOWN) || !_checkType(s, _type)) {
    _type = _detectType(_sequence);
  }
}

string SequenceBiologique::getSequence() {
  return _sequence;
}

void SequenceBiologique::setQuality(string q) {
  _quality = q;
}

double SequenceBiologique::getProbabilityOfError(size_t p) {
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

void SequenceBiologique::setType(SequenceBiologique::Type t) {
  if (_checkType(_sequence, t)) {
    _type = t;
  } else {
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
}

SequenceBiologique::Type SequenceBiologique::getType() {
  return _type;
}

void SequenceBiologique::clear() {
  _description = "";
  _sequence = "";
  _quality = "";
  _type = _detectType(_sequence);
}
