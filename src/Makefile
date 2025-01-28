CXX = g++

all: mon_prog

.PHONY: clean

mon_prog.o: mon_prog.cpp sequence_biologique.h
	$(CXX) mon_prog.cpp -c

sequence_biologique.o: sequence_biologique.cpp sequence_biologique.h
	$(CXX) sequence_biologique.cpp -c

mon_prog: mon_prog.o sequence_biologique.o
	$(CXX) mon_prog.o sequence_biologique.o -o mon_prog

clean:
	rm -f mon_prog.o sequence_biologique.o
	rm -f mon_prog
	rm -f *~
