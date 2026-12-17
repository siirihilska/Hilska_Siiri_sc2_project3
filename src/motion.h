#include <cmath>
#include <tuple>
#include <vector>
#include <mdspan>
#include <iostream>
#include <iomanip>

std::tuple<std::vector<int>, std::vector<double>, std::vector<double>> read_input();

template <typename T>
void print_simulation_stats(T view, int N, double t, int i, int s);

template <typename T>
std::tuple<double, double, double> force(int j, T view);

std::tuple<double, double, double> pos(double x, double y, double z, double vx, double vy, double vz, double ax, double ay, double az, double dt);

std::tuple<double, double, double> vel(double vx, double vy, double vz, double a0x, double a0y, double a0z, double a1x, double a1y, double a1z, double dt);
