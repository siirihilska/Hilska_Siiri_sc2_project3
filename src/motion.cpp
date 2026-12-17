#include "motion.h"

std::tuple<std::vector<int>, std::vector<double>, std::vector<double>> read_input() {

	std::vector<int> output_indices;

        // First, we'll set up an empty vector to store the number of objects and timestep values from the start of the input file
        std::vector<double> simulation_values;

        // Then, we'll create a separate vector to store the planetary values
        std::vector<double> planetary_values;

        double value;
        int index = 0;

        while (std::cin >> value){

        // The first three values of the files are added to the simulation value vector
          if (index < 2){
            output_indices.push_back(int(value));
          }

          if (index >= 2 && index < 5){
            simulation_values.push_back(value);
          }

        // The rest of the values are added to the planetary value vector

          if (index >= 5 && index < 5+simulation_values[0]*7){
            planetary_values.push_back(value);
          }

          index++;
        }

	return {std::move(output_indices), std::move(simulation_values), std::move(planetary_values)};
};

template <typename T>
void print_simulation_stats(T view, int N, double t, int i, int s) {
        std::cout << "Number of objects: " << N << "\n";
        std::cout << "Time from the beginning of the simulation: " << t << " s" << "\n";
        std::cout << "Steps from the beginning of the simulation: " << i << "\n";
        std::cout << "Number of iteration steps written to file: " << s << "\n";
        std::cout << "m\tx\ty\tz\tvx\tvy\tvz" << "\n";


        for (int j=0; j < view.extent(0); j++){
          for (int k=0; k < 7; k++){
            std::cout << view[j, k] << "\t";
          }
          std::cout << "\n";
        }
}
template void print_simulation_stats(
    std::mdspan<double, std::dextents<std::size_t, 2>>,
    int, double, int, int);

template <typename T>
std::tuple<double, double, double> force(int j, T view) {
	double fx = 0;
	double fy = 0;
	double fz = 0;
	double G = 6.67430e-11;

	for (int l = 0; l < view.extent(0); l++){
	  if (l==j){
	    continue;
	  }

	  double rx = view[l, 1] - view[j, 1];
	  double ry = view[l, 2] - view[j, 2];
	  double rz = view[l, 3] - view[j, 3];
	  double r = std::sqrt(rx*rx+ry*ry+rz*rz);

        double f = G*view[j,0]*view[l,0]/(r*r);

	fx += f*rx/r;
	fy += f*ry/r;
	fz += f*rz/r;

	}

	return {fx, fy, fz};
}

template std::tuple<double, double, double> force(
	int, std::mdspan<double, std::dextents<std::size_t, 2>>);

std::tuple<double, double, double> pos(double x, double y, double z, double vx, double vy, double vz, double ax, double ay, double az, double dt) {
	x += vx*dt + 0.5*ax*dt*dt;
	y += vy*dt + 0.5*ay*dt*dt;
	z += vz*dt + 0.5*az*dt*dt;

	return {x, y, z};
};

std::tuple<double, double, double> vel(double vx, double vy, double vz, double ax0, double ay0, double az0, double ax1, double ay1, double az1, double dt) {
	vx += 0.5*(ax0+ax1)*dt;
        vy += 0.5*(ay0+ay1)*dt;
        vz += 0.5*(az0+az1)*dt;

	return {vx, vy, vz};
};
