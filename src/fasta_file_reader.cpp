#include "fasta_file_reader.h"

FastaFileReader::FastaFileReader(const std::string &filename): FileReader() {
  open(filename);
}

bool FastaFileReader::_isSequenceStart(char c) const {
  return ((c == '>') || (c == ';'));
}

bool FastaFileReader::_isSequenceEnd(char c) const {
  return ((c == '>') || (c == ';'));
}

void FastaFileReader::_parseQuality() {
  // Rien à manger...
}

FileReader::Format FastaFileReader::getFormat() const {
  return FASTA;
}
