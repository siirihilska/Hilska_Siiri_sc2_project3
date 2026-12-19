#include "motion.h"
#include <fstream>

int main() {
	std::cout << std::setprecision(10);

	// First, we use the function read_input() from the file motion.cpp to store the values we need for the simulation
	auto[output_indices, simulation_values, planetary_values] = read_input();
	// All of the three above are vectors
	// output_indices has the values m and k (simulation data is printed every mth iteration and saved to the file every kth iteration)
	// simulation_values has the values for timestep length and amount of timesteps
	// planetary_values has the position and velocity values for the objects

	// From the planetary values, a container is created, having on a single row the mass, the position and the velocity of a single object
	int N = int(simulation_values[0]);

	auto view = std::mdspan(planetary_values.data(), N, 7);
	// A row has 7 columns, one for mass, one for each position component and one for each velocity component

	// Then, we start proceeding with the algorithm

	double t = 0.0; // Time variable initialization
	int s = 0; // s is used to keep track of the amount of steps appended to the output files

	// Vectors are created to store the acceleration values for back-to-back iterations
	std::vector<double> ax0(N), ay0(N), az0(N);
	std::vector<double> ax1(N), ay1(N), az1(N);

	// Creating a fstream and opening it for storing the simulation values
	std::ofstream my_fstream;
	my_fstream.open("./output.dat");

	// We loop through the amount of timesteps, starting from 0 which corresponds to initial values
	for (int i=0; i < simulation_values[2]+1; i++){

	  // If this is the beginning or the end of the simulation or every mth step, print stats at this moment
	  if (i == simulation_values[2] || i % output_indices[0] == 0){
	    print_simulation_stats(view, N, t, i, s);
	  }

	  // If this is every kth step, append values to the output file
	  if (i % output_indices[1] == 0){
	    for (int j=0; j < N; j++){
              for (int k=0; k < 7; k++){
                my_fstream << std::fixed << std::setprecision(20) << view[j, k]/149597870700 << "\t";
              }
              my_fstream << "\n";
            }
		s++;
	  }

	  // In each timestep we loop through the planets
	  for (int j=0; j < N; j++){

	    // First, calculate the total force affecting the object at that time
		auto[fx, fy, fz] = force(j, view);

	    // From which, we get the acceleration at that time
	    ax0[j] = fx/view[j,0];
	    ay0[j] = fy/view[j,0];
	    az0[j] = fz/view[j,0];
	  }

	// Then, update the position with the velocity Verlet
	for (int j = 0; j < N; j++){
            auto[x, y, z] = pos(view[j, 1], view[j, 2], view[j, 3], view[j, 4], view[j, 5], view[j, 6], ax0[j], ay0[j], az0[j], simulation_values[1]);

            view[j, 1] = x;
            view[j, 2] = y;
            view[j, 3] = z;
	}

    // After which we have to calculate the total force in the new positions

	for (int j=0; j < N; j++){
	  auto[fx, fy, fz] = force(j, view);
      
	  // From which, we get the acceleration at that time
      ax1[j] = fx/view[j,0];
      ay1[j] = fy/view[j,0];
      az1[j] = fz/view[j,0];

	}

	  // And now, we can update the velocity with the velocity Verlet
	  for (int j=0; j < N; j++){
	    auto[vx, vy, vz] = vel(view[j, 4], view[j, 5], view[j, 6], ax0[j], ay0[j], az0[j], ax1[j], ay1[j], az1[j], simulation_values[1]);
	    view[j, 4] = vx;
	    view[j, 5] = vy;
	    view[j, 6] = vz;
	  }

	t += simulation_values[1]; // Update time parameter
	}

	my_fstream.close(); // In the end, close fstream

	return 0;
}
