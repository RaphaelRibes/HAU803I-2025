#include <algorithm>
#include <iostream>
#include <list>
#include <string>
#include <vector>

using namespace std;

struct SuffixComparator {
  const string &ref;
  SuffixComparator(const string &r): ref(r) {
  }

  bool operator()(size_t i, size_t j) {
    int res = 0;
    size_t n = ref.size();
    while ((res == 0) && (i < n) && (j < n)) {
      if (ref[i] < ref[j]) {
        res = -1;
      } else {
        if (ref[i] > ref[j]) {
          res = 1;
        }
      }
      ++i;
      ++j;
    }
    if (res == 0) {
      if (i == n) {
        res = -1;
      } else {
        res = 1;
      }
    }
    return (res <= 0);
  }
};

void afficheTableSuffixes(const vector<size_t> &sa, const string &ref) {
  cout << " - <mot vide>" << endl;
  for (size_t i = 0; i < sa.size(); ++i) {
    cout << " - " << i << ": " << sa[i] << " ('";
    for (size_t p = sa[i]; p < ref.size(); ++p) {
      cout << ref[p];
    }
    cout << "')" << endl;
  }
}

void tableSuffixes(const string &s) {
  vector<size_t> sa;
  for (size_t i = 0; i < s.size(); ++i) {
    sa.push_back(i);
  }
  SuffixComparator comp(s);
  sort(sa.begin(), sa.end(), comp);
  cout << "Table des suffixes de '" << s << "' :" << endl;
  afficheTableSuffixes(sa, s);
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
