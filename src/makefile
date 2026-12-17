CXX = g++-16
CXXFLAGS = -std=c++26

SRC = src.cpp
MOTION = motion.cpp
EXE = src

all: $(EXE)

$(EXE): src.o motion.o
	$(CXX) $(CXXFLAGS) src.o motion.o -o $(EXE)

motion.o: motion.cpp
	$(CXX) $(CXXFLAGS) motion.cpp -c -o motion.o

src.o: src.cpp
	$(CXX) $(CXXFLAGS) src.cpp -c -o src.o

clean:
	rm -f $(EXE) *.o
