#include "file_reader.h"

#include <iostream>
#include <limits>

using namespace std;

FileReader::FileReader(const string &filename):
  _filename(), _ifs(), _line(0), _column(0) {
  open(filename);
}

void FileReader::_parseError(char c) {
  cerr << "Avertissement: fichier '" << getFilename() << "' mal formé." << endl;
  if (!_sb.getDescription().empty()) {
    cerr << "[Séquence '" << _sb.getDescription() << "']" << endl;
  }
  cerr << "Le caractère '" << c << "' a été trouvé à la ligne " << getLine()
       << " et à la colonne " << getColumn() << " mais n'était pas attendu." << endl;
}

void FileReader::open(const string &filename) {
  close();
  if (!filename.empty()) {
    _ifs.open(filename.c_str());
    if (_ifs) {
      _filename = filename;
    } else {
      close();
    }
  }
}

void FileReader::close() {
  _ifs.close();
  _filename = "";
  _line = _column = 0;
}

string FileReader::getFilename() const {
  return _filename;
}

size_t FileReader::getLine() const {
  return _ifs ? _line + 1 : _line;
}

size_t FileReader::getColumn() const {
  return _ifs ? _column + 1 : _column;
}

FileReader::Format FileReader::getFormat() const {
  return UNKNOWN;
}

bool FileReader::setSequenceType(SequenceBiologique::Type t) {
  return _sb.setType(t);
}

void FileReader::clearCurrentSequence() {
  SequenceBiologique::Type t = _sb.getType();
  _sb.clear();
  _sb.setType(t);
}

bool FileReader::nextSequence() {
  if (!_ifs) return false;

  int state = 0;
  // state 0 => lecture de la description
  // state 1 => lecture de la séquence nucléotidique
  // state 2 => fin de la séquence

  // Sauvegarde du type de séquence (UNKNOWN tant qu'aucune séquence
  // n'a été lue depuis l'ouverture du fichier).
  SequenceBiologique::Type t = _sb.getType();

  _sb.clear();

  // On force le type de la séquence à être identique à celui des
  // précédentes séquences.
  _sb.setType(t);

  while (_ifs && (state < 2)) {
    int c = _ifs.peek();
    bool char_consummed = false;
    if (c != -1) { // -1 <=> fin de fichier
      // cout << "Le caractère à la colonne " << _column
      //      << " de la ligne " << _line
      //      << " avec le code " << c << " a été lu,"
      //      << " il correspond au caractère '" << (char) c << "'" << endl;
      if (state == 0) {
        c = _ifs.get();
        char_consummed = true;
        if (c > 32) { // Donc caractère visible
          if (_column == 0) {
            if (_isSequenceStart(c)) {
              state = 1;
              string d;
              getline(_ifs, d);
              ++_line;
              _column = 0;
              char_consummed = false;
              _sb.setDescription(d);
            } else {
              _parseError(c);
            }
          } else { // Le caractère n'est pas en début de ligne
            _parseError(c);
          }
        }
      } else {
        if ((_column == 0)
            && (_isSequenceEnd(c))) {
          _parseQuality();
          state = 2;
        } else {
          // Séquence en cours
          c = _ifs.get();
          char_consummed = true;
          switch (c) {
          case ';':
            // Commentaire jusqu'à la fin de la ligne
            _ifs.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            ++_line;
            _column = 0;
            char_consummed = false;
            break;
          case ' ':
          case '\t':
          case '\n':
            break;
          default:
            if (_sb.isValid(c)) {
              string s = _sb.getSequence();
              s += c;
              _sb.setSequence(s);
            } else {
              _parseError(c);
            }
          }
        }
      }

      if (char_consummed) {
        if (c == 10) { // 10 <=> '\n'
          ++_line;
          _column = 0;
        } else {
          ++_column;
        }
      }
    }
  }
  return (state > 0);
}

SequenceBiologique FileReader::getCurrentSequence() const {
  return _sb;
}

char FileReader::getFirstVisibleChar(const string &filename) {
  ifstream ifs(filename.c_str());
  if(!ifs) return '\0';
  int prev_char = -1, cur_char = -1;
  while (ifs && (cur_char <= 32)) {
    prev_char = cur_char;
    cur_char = ifs.get();
  }
  if (!ifs || (prev_char != -1) || (prev_char != 10)) {
    cur_char = 0;
  }
  return cur_char;
}
