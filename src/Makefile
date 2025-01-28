CXX = g++

all: mon_prog

.PHONY: clean

.cpp.o:
	$(CXX) $< -c

mon_prog.o: mon_prog.cpp sequence_biologique.h

sequence_biologique.o: sequence_biologique.cpp sequence_biologique.h

mon_prog: mon_prog.o sequence_biologique.o
	$(CXX) $^ -o $@

clean:
	rm -f mon_prog.o sequence_biologique.o
	rm -f mon_prog
	rm -f *~
