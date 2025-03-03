#include <algorithm>
#include <iostream>
#include <list>
#include <string>
#include <vector>

using namespace std;

void afficheTableSuffixes(const vector<string> &sa) {
  cout << " - <mot vide>" << endl;
  for (size_t i = 0; i < sa.size(); ++i) {
    cout << " - " << i << ": '" << sa[i] << "'" << endl;
  }
}

void tableSuffixes(const string &s) {
  vector<string> sa;
  for (size_t i = 0; i < s.size(); ++i) {
    sa.push_back(s.substr(i));
  }
  sort(sa.begin(), sa.end());
  cout << "Table des suffixes de '" << s << "' :" << endl;
  afficheTableSuffixes(sa);  
}

int main(int argc, char **argv) {
  list<string> l;
  
  if (argc < 2) {
    cerr << "Usage: " << argv[0] << " [mot1] [mot2] ..." << endl;
    l.push_back("ROUDOUDOU");
  } else {
    for (int i = 1; i < argc; ++i) {
      l.push_back(argv[i]);
    }
  }

  for (list<string>::const_iterator it = l.begin();
       it != l.end();
       ++it) {
    tableSuffixes(*it);
  }

  return 0;
}
