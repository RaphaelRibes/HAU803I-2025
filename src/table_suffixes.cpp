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
