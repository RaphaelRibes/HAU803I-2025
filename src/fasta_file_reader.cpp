#include "fasta_file_reader.h"

FastaFileReader::FastaFileReader() {
}

FastaFileReader::FastaFileReader(const std::string &filename) {
  open(filename);
}

bool FastaFileReader::_isSequenceStart(char c) {
  return ((c == '>') || (c == ';'));
}

bool FastaFileReader::_isSequenceEnd(char c) {
  return ((c == '>') || (c == ';'));
}

void FastaFileReader::_parseQuality() {
  // Rien à manger...
}

FileReader::Format FastaFileReader::getFormat() {
  return FASTA;
}
