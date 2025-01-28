CXX = g++

PROG = mon_prog

SOURCES = mon_prog.cpp sequence_biologique.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(PROG)

.PHONY: clean
.SUFFIXES: .h .cpp .o

.cpp.o:
	$(CXX) $< -c

mon_prog.o: mon_prog.cpp sequence_biologique.h

sequence_biologique.o: sequence_biologique.cpp sequence_biologique.h

$(PROG): $(OBJECTS)
	$(CXX) $^ -o $@

clean:
	rm -f $(OBJECTS)
	rm -f $(PROG)
	rm -f *~
