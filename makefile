CXX = g++-16
CXXFLAGS = -std=c++26

SRC = ./src/src.cpp
MOTION = ./src/motion.cpp
EXE = ./run/src

all: $(EXE)

$(EXE): src.o motion.o
	$(CXX) $(CXXFLAGS) src.o motion.o -o $(EXE)

motion.o: $(MOTION)
	$(CXX) $(CXXFLAGS) $(MOTION) -c -o motion.o

src.o: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -c -o src.o

clean:
	rm -f $(EXE) *.o
