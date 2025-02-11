##############################################################################
# Copyright 2024-2025 -- Alban Mancheron                                     #
#                                                                            #
# Author: Alban Mancheron <alban.mancheron@umontpellier.fr>                  #
#                                                                            #
##############################################################################
#                                                                            #
# Ce logiciel est un programme informatique servant à illustrer les concepts #
# de DevOps vus dans le cadre de l'UE HAU803I.                               #
#                                                                            #
# Ce logiciel est régi par la licence CeCILL soumise au droit français et    #
# respectant les principes de diffusion des logiciels libres. Vous pouvez    #
# utiliser, modifier et/ou redistribuer ce programme sous les conditions     #
# de la licence CeCILL telle que diffusée par le CEA, le CNRS et l'INRIA     #
# sur le site "http://www.cecill.info".                                      #
#                                                                            #
# En contrepartie de l'accessibilité au code source et des droits de copie,  #
# de modification et de redistribution accordés par cette licence, il n'est  #
# offert aux utilisateurs qu'une garantie limitée.  Pour les mêmes raisons,  #
# seule une responsabilité restreinte pèse sur l'auteur du programme,  le    #
# titulaire des droits patrimoniaux et les concédants successifs.            #
#                                                                            #
# A cet égard  l'attention de l'utilisateur est attirée sur les risques      #
# associés au chargement,  à l'utilisation,  à la modification et/ou au      #
# développement et à la reproduction du logiciel par l'utilisateur étant     #
# donné sa spécificité de logiciel libre, qui peut le rendre complexe à      #
# manipuler et qui le réserve donc à des développeurs et des professionnels  #
# avertis possédant  des  connaissances  informatiques approfondies.  Les    #
# utilisateurs sont donc invités à charger  et  tester  l'adéquation  du     #
# logiciel à leurs besoins dans des conditions permettant d'assurer la       #
# sécurité de leurs systèmes et ou de leurs données et, plus généralement,   #
# à l'utiliser et l'exploiter dans les mêmes conditions de sécurité.         #
#                                                                            #
# Le fait que vous puissiez accéder à cet en-tête signifie que vous avez     #
# pris connaissance de la licence CeCILL, et que vous en avez accepté les    #
# termes.                                                                    #
#                                                                            #
##############################################################################


###################################
# Configuration de la compilation #
###################################

# Compilateur C+
CXX = g++

# Options de compilation
CXXFLAGS = -Wall -Wextra -ansi -pedantic

# Options pour l'édition des liens
LDFLAGS = 


######################
# Fichiers du projet #
######################

# Définit la variable contenant le nom du programme à générer par défaut
PROG = mon_prog

# Sources du programme
SOURCES = mon_prog.cpp sequence_biologique.cpp file_reader.cpp fasta_file_reader.cpp

# Composants binaires du programme
OBJECTS = $(SOURCES:.cpp=.o)


####################
# Liste des cibles #
####################

# Cibles factices
.PHONY: all clean

# Suffixes des fichiers à gérer
.SUFFIXES: .h .cpp .o


####################
# Cible par défaut #
####################

all: $(PROG)


############################
# Dépendances des fichiers #
############################

fasta_file_reader.o: fasta_file_reader.cpp fasta_file_reader.h file_reader.h sequence_biologique.h

file_reader.o: file_reader.cpp file_reader.h sequence_biologique.h

mon_prog.o: mon_prog.cpp sequence_biologique.h file_reader.h fasta_file_reader.h

sequence_biologique.o: sequence_biologique.cpp sequence_biologique.h


#######################
# Recettes génériques #
#######################


# Composants binaires
.cpp.o:
	$(CXX) $(CXXFLAGS) $< -c

# Le programme
$(PROG): $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o $@

# Nettoyage
clean:
	rm -f $(OBJECTS)
	rm -f $(PROG)
	rm -f *~
