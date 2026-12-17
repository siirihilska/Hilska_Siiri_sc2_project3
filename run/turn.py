import numpy as np

input_file = "output.dat"
output_file = "planets.xyz"

# Read the original data
data = np.loadtxt(input_file)

# Check the data
if data.ndim == 1:
    data = data.reshape(1, -1)

if data.shape[1] != 7:
    raise ValueError("Expected 7 columns per row.")

if len(data) % 2 != 0:
    raise ValueError("Number of rows must be divisible by 2.")

# Two planets per time step
num_frames = len(data) // 2
num_planets = 2

with open(output_file, "w") as f:

    for frame in range(num_frames):

        # Extract the two planets
        frame_data = data[frame*2:(frame+1)*2]

        # XYZ format: number of particles
        f.write(f"{num_planets}\n")

        # Frame information
        f.write(f"Time = {frame}\n")

        for planet in range(num_planets):

            x, y, z = frame_data[planet, 1:4]

            # Write particle name and coordinates (km)
            f.write(
                f"Planet{planet+1} "
                f"{x:.12e} {y:.12e} {z:.12e}\n"
            )

print(f"Conversion complete!")
print(f"Number of frames: {num_frames}")
print(f"Output file: {output_file}")
