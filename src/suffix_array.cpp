/*****************************************************************************
* Copyright 2024-2025 -- Alban Mancheron                                                                         *
*                                                                                                                                                        *
* Author: Alban Mancheron <alban.mancheron@umontpellier.fr>                                    *
*                                                                                                                                                        *
******************************************************************************
*                                                                                                                                                        *
* Ce logiciel est un programme informatique servant à illustrer les concepts *
* de DevOps vus dans le cadre de l'UE HAU803I.                                                             *
*                                                                                                                                                        *
* Ce logiciel est régi par la licence CeCILL soumise au droit français et        *
* respectant les principes de diffusion des logiciels libres. Vous pouvez        *
* utiliser, modifier et/ou redistribuer ce programme sous les conditions         *
* de la licence CeCILL telle que diffusée par le CEA, le CNRS et l'INRIA         *
* sur le site "http://www.cecill.info".                                                                            *
*                                                                                                                                                        *
* En contrepartie de l'accessibilité au code source et des droits de copie,    *
* de modification et de redistribution accordés par cette licence, il n'est    *
* offert aux utilisateurs qu'une garantie limitée.    Pour les mêmes raisons,    *
* seule une responsabilité restreinte pèse sur l'auteur du programme,    le        *
* titulaire des droits patrimoniaux et les concédants successifs.                        *
*                                                                                                                                                        *
* A cet égard    l'attention de l'utilisateur est attirée sur les risques            *
* associés au chargement,    à l'utilisation,    à la modification et/ou au            *
* développement et à la reproduction du logiciel par l'utilisateur étant         *
* donné sa spécificité de logiciel libre, qui peut le rendre complexe à            *
* manipuler et qui le réserve donc à des développeurs et des professionnels    *
* avertis possédant    des    connaissances    informatiques approfondies.    Les        *
* utilisateurs sont donc invités à charger    et    tester    l'adéquation    du         *
* logiciel à leurs besoins dans des conditions permettant d'assurer la             *
* sécurité de leurs systèmes et ou de leurs données et, plus généralement,     *
* à l'utiliser et l'exploiter dans les mêmes conditions de sécurité.                 *
*                                                                                                                                                        *
* Le fait que vous puissiez accéder à cet en-tête signifie que vous avez         *
* pris connaissance de la licence CeCILL, et que vous en avez accepté les        *
* termes.                                                                                                                                        *
*                                                                                                                                                        *
*****************************************************************************/

#include "suffix_array.h"

#include <algorithm>
#include <cassert>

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

size_t SuffixArray::_longuestCommonPrefix(size_t p1, size_t p2) const {
    size_t n = _reference.length();
    size_t i = 0;
    while ((p1 < n) && (p2 < n) && (_reference[p1] == _reference[p2])) {
        ++p1;
        ++p2;
        ++i;
    }
    return i;
}

size_t SuffixArray::_longuestCommonPrefix(const string &a, size_t p) const {
    size_t i = 0;
    while ((i < a.length()) && (p < _reference.length()) && (a[i] == _reference[p])) {
        ++p;
        ++i;
    }
    return i;
}

size_t SuffixArray::_longuestCommonPrefix(const string &a, const string &b, size_t i) {
    while ((a.length() < i) && (b.length() < i) && (a[i] == b[i])) {
        ++i;
    }
    return i;
}

size_t SuffixArray::_getAnOccurrence(const string &f, size_t from, size_t to) const {
    bool trouve = false;
    size_t p = (size_t) -1;
    if ((to == (size_t) -1) || (to > _reference.length())) {
        to = _reference.length();
    }
    while ((from < to) && !trouve) {
        p = (from + to) / 2;
        size_t l = _longuestCommonPrefix(f, _sa[p]);
        if (l == f.length()) {
            trouve = true;
        } else {
            assert(l < f.length());
            if ((l < _reference.length() - _sa[p]) && (f[l] < _reference[_sa[p] + l])) {
                to = p;
            } else {
                from = p + 1;
            }
            p = (size_t) -1;
        }
    }
    return p;
}

pair<size_t, size_t> SuffixArray::_getOccurrenceRange(const string &f, size_t from, size_t to) const {
    pair<size_t, size_t> range;
    range.first = range.second = _getAnOccurrence(f, from, to);
    cout << " - " << range.first << " " << range.second << endl;
    if (range.first != (size_t) -1) {
        while ((range.first != (size_t) -1) && (_lcp[range.first] >= f.length())) {
            --range.first;
        }
        ++range.second;
        while ((range.second < _lcp.size()) && (_lcp[range.second] >= f.length())) {
            ++range.second;
        }
    }
    cout << " - " << range.first << " " << range.second << endl;
    return range;
}

SuffixArray::SuffixArray(const string &sequence):
    _reference(sequence), _sa(), _lcp() {
    _sa.reserve(_reference.size());
    _lcp.reserve(_reference.size());
    for (size_t i = 0; i < _reference.size(); ++i) {
        _sa.push_back(i);
    }
    SuffixComparator comp(_reference);
    sort(_sa.begin(), _sa.end(), comp);
    _lcp.push_back(0);
    for (size_t i = 1; i < _sa.size(); ++i) {
        _lcp.push_back(_longuestCommonPrefix(_sa[i - 1], _sa[i]));
    }
}

void SuffixArray::print(ostream &os) const {
    os << " - <mot vide>" << endl;
    for (size_t i = 0; i < _sa.size(); ++i) {
        os << " - " << i << ": " << _sa[i]
             << " [LCP: " << _lcp[i] << "]"
             << " ('";
        for (size_t p = _sa[i]; p < _reference.size(); ++p) {
            os << _reference[p];
        }
        os << "')" << endl;
    }
}

bool SuffixArray::hasFactor(const string &f) const {
    return _getAnOccurrence(f) != (size_t) -1;
}

size_t SuffixArray::nbOccurrences(const string &f) const {
    size_t res = 0;
    pair<size_t, size_t> range = _getOccurrenceRange(f);
    if (range.first != (size_t) -1) {
        res = range.second - range.first;
    }
    return res;
}

list<size_t> SuffixArray::factorPositions(const string &f) const {
    list<size_t> res;
    pair<size_t, size_t> range = _getOccurrenceRange(f);
    if (range.first != (size_t) -1) {
        while (range.first < range.second) {
            res.push_back(_sa[range.first]);
            ++range.first;
        }
    }
    return res;
}

string SuffixArray::getFactor(size_t p, size_t n) const {
    return _reference.substr(_sa[p], n != (size_t) -1 ? _sa[p] + n : n);
}
