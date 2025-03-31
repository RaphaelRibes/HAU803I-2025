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

#include "encoded_sequence.h"

#include <cassert>
#include <list>
#include <string>

using namespace std;

int main(int argc, char **argv) {
  list<string> l;

  if (argc < 2) {
    cerr << "Usage: " << argv[0] << " [sequence1] [sequence2] ..." << endl;
    l.push_back("CAcgaagccGTCAactgcatgcaCATGCATACG");
  } else {
    for (int i = 1; i < argc; ++i) {
      l.push_back(argv[i]);
    }
  }

  for (list<string>::const_iterator it = l.begin();
       it != l.end();
       ++it) {

    EncodedSequence es = *it;

    cout << "Encodage de la séquence '" << *it << "'" << endl
         << " - vide ou pas vide: " << es.empty() << " (" << it->empty() << " attendu)" << endl
         << " - longueur: " << es.length() << " (" << it->length() << " attendu)" << endl
         << " - premier caractère: '" << es.front() << " ('" << it->front() << "' attendu)" << endl
         << " séquence complète: '";
    es.print();
    cout << "'" << endl;
    assert(es.empty() == it->empty());
    assert(es.length() == it->length());
    for(size_t i = 0; i < es.length(); ++i) {
      assert(es.at(i) == toupper(it->at(i)));
    }

    cout << "Modifications de la séquence:" << endl;
    es.set(0, 'G');
    cout << "Changement du premier caractère en 'G' => '" << es.at(0) << "'" << endl
         << "La séquence est maintenant '";
    es.print();
    cout << "'" << endl;
    assert(es.at(0) == 'G');
    cout << "Ajout du caractère 'T' à la fin => '";
    es.push_back('T');
    cout << es.back() << "'" << endl
         << "La séquence est finalement '";
    es.print();
    cout << "'" << endl;
    assert(es.back() == 'T');

    EncodedSequence es2 = es;
    cout << "Copie de la séquence es dans es2" << endl;
    es2.print();
    cout << endl;
    assert(es.capacity() == es2.capacity());
    assert(es.length() == es2.length());
    for(size_t i = 0; i < es.length(); ++i) {
      assert(es.at(i) == es2.at(i));
    }
    es2.set(0, 'T');
    cout << "Premier caractère de es2 : " << es2.front() << endl;
    cout << "Premier caractère de es : " << es.front() << endl;
    assert(es.front() != es2.front());

    es = es2;
    cout << "Affectation de la séquence es2 dans la séquence es" << endl;
    es.print();
    cout << endl;
    assert(es.capacity() == es2.capacity());
    assert(es.length() == es2.length());
    for(size_t i = 0; i < es.length(); ++i) {
      assert(es.at(i) == es2.at(i));
    }
    es.set(0, 'A');
    cout << "Premier caractère de es : " << es.front() << endl;
    cout << "Premier caractère de es2 : " << es2.front() << endl;
    assert(es.front() != es2.front());

    es2 = es2;
    cout << "Affectation de la séquence es2 dans la séquence es" << endl;
    es.print();
    cout << endl;
    assert(es.capacity() == es2.capacity());
    assert(es.length() == es2.length());
    for(size_t i = 0; i < es.length(); ++i) {
      assert(es.at(i) == es2.at(i));
    }
    es.set(0, 'A');
    cout << "Premier caractère de es : " << es.front() << endl;
    cout << "Premier caractère de es2 : " << es2.front() << endl;
    assert(es.front() != es2.front());


  }

  cout << "That's All, Folks!!!" << endl;
  return 0;
}
