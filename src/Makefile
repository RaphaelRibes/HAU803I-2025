CXX = g++
CXXFLAGS = -Wall -Wextra -ansi -pedantic
LDFLAGS = 

PROG = mon_prog

SOURCES = mon_prog.cpp sequence_biologique.cpp file_reader.cpp fasta_file_reader.cpp
OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all clean
.SUFFIXES: .h .cpp .o

all: $(PROG)

.cpp.o:
	$(CXX) $(CXXFLAGS) $< -c

fasta_file_reader.o: fasta_file_reader.cpp fasta_file_reader.h file_reader.h sequence_biologique.h

file_reader.o: file_reader.cpp file_reader.h sequence_biologique.h

mon_prog.o: mon_prog.cpp sequence_biologique.h file_reader.h fasta_file_reader.h

sequence_biologique.o: sequence_biologique.cpp sequence_biologique.h

$(PROG): $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o $@

clean:
	rm -f $(OBJECTS)
	rm -f $(PROG)
	rm -f *~
