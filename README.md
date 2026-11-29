# C++ Ray Tracer

A CPU-based ray tracer built in C++ while working through *Ray Tracing in One Weekend*. This project explores ray intersections, camera sampling, and material-based light scattering.

## Progress

![Ray tracer progress render](image.png)

The renderer currently includes:

- Sphere intersections with closest-hit selection across a scene.
- Surface normals oriented against the incoming ray.
- A camera class that handles image setup, ray generation, and rendering.
- Anti-aliasing through random samples within each pixel.
- A material system: each sphere holds a `shared_ptr<material>` that decides how rays scatter.
  - **Lambertian** (diffuse) surfaces, with a near-zero check on the scatter direction.
  - **Metal** (mirror) surfaces that reflect the incoming ray.
- Recursive ray tracing limited by a maximum bounce depth.
- A sky gradient and plain-text PPM image output.

The default scene has a large ground sphere and three spheres in a row: a diffuse blue one in the middle and a metal one on each side. It renders at **400 × 225 pixels** with **50 samples per pixel**.

> `image.png` may show an earlier render from before materials were added. Re-render to see the current scene.

## Build and Run

You need a C++17 compiler such as Clang or GCC. There are no external library dependencies.

Change into your `ray-tacer` checkout first, since the paths below are relative to it:

```sh
cd /path/to/ray-tacer
mkdir -p build
clang++ -std=c++17 -O2 -x c++ srcs/main -o build/ray-tacer
./build/ray-tacer > image.ppm
```

You can substitute `g++` for `clang++`. The `-x c++` flag is needed because `srcs/main` has no file extension.

Image data goes to standard output, while scanline progress goes to standard error. The generated `image.ppm` can be opened in a PPM-compatible image viewer. On macOS:

```sh
open image.ppm
```

## Configure the Render

Edit the camera settings in `srcs/main` before calling `render()`:

```cpp
camera cam;
cam.aspect_ratio = 16.0 / 9.0;
cam.image_width = 400;
cam.render(world);
```

`samples_per_pix` (default 50) and `max_depth` (default 50) are public members of `camera` and can be set the same way. Use a positive image width and aspect ratio, and a positive whole number of samples. Image height is calculated from the width and aspect ratio. More samples reduce noise and smooth edges, but take longer to render.

Create materials, then pass one to each sphere you add to `world`:

```cpp
auto ground = make_shared<lambertian>(colour(0.8, 0.8, 0.0));
auto mirror = make_shared<metal>(colour(0.8, 0.8, 0.8));

world.add(make_shared<sphere>(point3(0, -100.5, -1), 100, ground));
world.add(make_shared<sphere>(point3(-1, 0, -1), 0.5, mirror));
```

The sphere arguments are center, radius, and material. The camera sits at the origin looking down the negative z axis.

## How It Works

A ray is represented by `P(t) = O + tD`, where `O` is its origin, `D` is its direction, and `t` is a parameter along the ray. The camera sends rays through randomly selected positions within each pixel.

For each ray, the scene finds the closest sphere intersection within the allowed interval. At a hit, the sphere's material decides what happens:

- **Lambertian** picks a direction from the surface normal plus a random unit vector.
- **Metal** reflects the incoming direction about the surface normal.

Either material returns an attenuation colour and a scattered ray. The renderer traces the scattered ray with one less bounce of depth and multiplies the result by the attenuation. Rays that miss the scene return the sky gradient, and rays that run out of depth return black.

The camera averages all samples for a pixel. The colour writer clamps the result and converts it to integer RGB values for the PPM file.

## Project Structure

```text
srcs/
├── main             # Scene construction, materials, and camera settings
├── camera.h         # Camera setup, sampling, and recursive rendering
├── material.h       # Material base class, lambertian, and metal
├── hittable.h       # Intersection interface and hit records
├── hittable_list.h  # Scene objects and closest-hit selection
├── sphere.h         # Sphere intersection implementation
├── interval.h       # Numeric bounds and clamping
├── ray.h            # Ray origin, direction, and points along a ray
├── vec3.h           # Vector math, random directions, and reflection
├── colour.h         # RGB conversion and PPM pixel output
└── utils.h          # Shared constants, random numbers, and includes
```

## Work in Progress

Dielectric refraction, metal fuzziness, a positionable camera, depth of field, and gamma correction are on a seperate branch. Multithreaded rendering lives on the separate `multithreading` branch and is not part of `main`.

Secondary intersections use a small positive lower bound (0.001) to avoid self-intersections.
