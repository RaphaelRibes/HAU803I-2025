#include "sequence_biologique.h"

using namespace std;

SequenceBiologique::SequenceBiologique() {
  _description = "";
  _sequence = "";
  _quality = "";
  _type = UNKNOWN;
}

SequenceBiologique::SequenceBiologique(string d) {
  _description = d;
  _sequence = "";
  _quality = "";
  _type = UNKNOWN;
}

SequenceBiologique::SequenceBiologique(string d, string s) {
  _description = d;
  _sequence = s;
  _quality = "";
  _type = UNKNOWN;
}

SequenceBiologique::SequenceBiologique(string d, string s, string q) {
  _description = d;
  _sequence = s;
  _quality = q;
  _type = UNKNOWN;
}

void SequenceBiologique::setDescription(string d) {
  _description = d;
}

string SequenceBiologique::getDescription() {
  return _description;
}

void SequenceBiologique::setSequence(string s) {
  _sequence = s;
}

string SequenceBiologique::getSequence() {
  return _sequence;
}

void SequenceBiologique::setQuality(string q) {
  _quality = q;
}

double SequenceBiologique::getQuality(size_t p) {
  return 0.;
}

void SequenceBiologique::setType(SequenceBiologique::Type t) {
  _type = t;
}

SequenceBiologique::Type SequenceBiologique::getType() {
  return _type;
}

void SequenceBiologique::clear() {
  _description = "";
  _sequence = "";
  _quality = "";
  _type = UNKNOWN;
}
