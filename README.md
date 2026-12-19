# Hilska_Siiri_sc2_project3

This is a code for simulating planetary motion using the velocity Verlet algorithm

Compilation:

Either use the makefile by running make in the current directory,
or in the directory src run:

g++-16 -std=c++26 motion.cpp -c -o motion.o 

g++-16 -std=c++26 src.cpp -c -o src.o

g++-16 -std=c++26 src.o motion.o -o ./../run/src



Running the code:

In the directory containing the executable (run if compilation was done using these instructions), run:

./src < input.dat
