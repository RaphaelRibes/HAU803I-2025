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
}

string SequenceBiologique::getDescription() {
}

void SequenceBiologique::setSequence(string s) {
}

string SequenceBiologique::getSequence() {
}

void SequenceBiologique::setQuality(string q) {
}

double SequenceBiologique::getQuality(size_t p) {
}

void SequenceBiologique::setType(SequenceBiologique::Type t) {
}

SequenceBiologique::Type SequenceBiologique::getType() {
}

void SequenceBiologique::clear() {
}
