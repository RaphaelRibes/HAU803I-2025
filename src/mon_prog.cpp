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

#include <iostream>

#include "sequence_biologique.h"
#include "file_reader.h"
#include "fasta_file_reader.h"

using namespace std;

void usage(const string &progname) {
  cerr << "Usage: " << progname
       << " <fichier> [ <fichier> ...]"
       << endl;
}

void processSequence(const SequenceBiologique &sb) {
  cout << "On dispose de la séquence '" << sb.getDescription() << "'"
       << " de taille " << sb.getSequence().length() << " :" << endl
       << sb.getSequence() << endl;
}

int main(int argc, char *argv[]) {

  if (argc <= 1) {
    usage(argv[0]);
    return 1;
  }

  FastaFileReader reader;
  for (int i = 1; i < argc; ++i) {
    cout << "Ouverture du fichier '" << argv[i] << "'" << endl;
    reader.open(argv[i]);
    reader.setSequenceType(SequenceBiologique::EXTENDED_DNA);
    cout << "=> Fichier '" << reader.getFilename() << "' ouvert" << endl;
    while (reader.nextSequence()) {
      processSequence(reader.getCurrentSequence());
    }
    cout << "Fermeture du fichier '" << reader.getFilename() << "'" << endl
         << "==================================================" << endl;
  }

  cout << "That's All, Folks" << endl;
  return 0;
}
