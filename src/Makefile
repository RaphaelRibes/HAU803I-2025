CXX = g++
CXXFLAGS = -Wall -Wextra -ansi -pedantic
LDFLAGS = 

PROG = mon_prog

SOURCES = mon_prog.cpp sequence_biologique.cpp
OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all clean
.SUFFIXES: .h .cpp .o

all: $(PROG)

.cpp.o:
	$(CXX) $(CXXFLAGS) $< -c

mon_prog.o: mon_prog.cpp sequence_biologique.h

sequence_biologique.o: sequence_biologique.cpp sequence_biologique.h

$(PROG): $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o $@

clean:
	rm -f $(OBJECTS)
	rm -f $(PROG)
	rm -f *~
