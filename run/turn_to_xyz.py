
import numpy as np

input_file = "output.dat"
output_file = "planets.extxyz"

# Order must match the order of objects in each frame
planet_names = [
    "Sun",
    "Mercury",
    "Venus",
    "Earth",
    "Mars",
    "Jupiter",
    "Saturn",
    "Uranus",
    "Neptune"
]

planet_radii = [
    0.95700,  # Sun
    0.024397,   # Mercury
    0.060518,   # Venus
    0.0005,  # Earth
    0.033895,   # Mars
    0.69911,  # Jupiter
    0.58232,  # Saturn
    0.45362,   # Uranus
    0.44622,    # Neptune
]

num_planets = len(planet_names)

# Read original data
data = np.loadtxt(input_file)

if data.ndim == 1:
    data = data.reshape(1, -1)

if data.shape[1] != 7:
    raise ValueError("Expected 7 columns.")

if len(data) % num_planets != 0:
    raise ValueError("Number of rows must be divisible by 9.")

num_frames = len(data) // num_planets

with open(output_file, "w") as f:

    for frame in range(num_frames):

        start = frame * num_planets
        end = (frame + 1) * num_planets

        frame_data = data[start:end]

        # Extended XYZ header
        f.write(f"{num_planets}\n")

        f.write(
            'Lattice="1 0 0 0 1 0 0 0 1" '
            'Properties=species:S:1:pos:R:3:'
            'radius:R:1:mass:R:1:velo:R:3 '
            f'pbc="F F F" Time={frame/12}\n'
        )

        for planet in range(num_planets):

            mass, x, y, z, vx, vy, vz = frame_data[planet]

            radius = planet_radii[planet]
            name = planet_names[planet]

            f.write(
                f"{name} "
                f"{x:.12e} {y:.12e} {z:.12e} "
                f"{radius:.12e} "
                f"{mass:.12e} "
                f"{vx:.12e} {vy:.12e} {vz:.12e}\n"
            )

print("Conversion complete!")
print(f"Frames: {num_frames}")
print(f"Objects per frame: {num_planets}")
print(f"Output: {output_file}")

