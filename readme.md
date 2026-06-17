# Animated Ray Tracer

A multi-threaded CPU path tracer written in C++ based on Peter Shirley's *Ray Tracing in One Weekend* series.

The project renders an animated orbit around the classic random-spheres scene, producing a sequence of PPM frames that can be combined into a video.

## Preview

<p align="center">
  <img src="preview.gif" alt="Animation Preview" width="800">
</p>

## Features

* Recursive Monte Carlo path tracing
* Lambertian, metal, and dielectric materials
* Anti-aliasing through stochastic multi-sampling
* Gamma-corrected image output
* Procedurally generated random-spheres scene
* Camera orbit animation
* Multi-threaded frame rendering
* Export to PPM image sequences

## Example Scene

The renderer generates:

* A large ground sphere
* Hundreds of randomly placed spheres
* Randomized diffuse, metallic, and glass materials
* Three large showcase spheres:

  * Glass
  * Diffuse
  * Metal

## Build

```bash
g++ -std=c++17 -O2 -pthread main.cpp -o raytracer
```

## Run

Create an output directory and start rendering:

```bash
mkdir -p frames
./raytracer
```

Frames will be written as:

```text
frames/frame000.ppm
frames/frame001.ppm
frames/frame002.ppm
...
```

## Generate Video

Convert the rendered frames into an MP4:

```bash
ffmpeg -framerate 30 \
       -i frames/frame%03d.ppm \
       -c:v libx264 \
       -pix_fmt yuv420p \
       output.mp4
```

## Configuration

Most settings can be adjusted in `main.cpp`.

| Parameter           | Description                        |
| ------------------- | ---------------------------------- |
| `number_frames`     | Total animation frames             |
| `image_width`       | Output resolution                  |
| `samples_per_pixel` | Anti-aliasing quality              |
| `max_depth`         | Maximum ray bounce depth           |
| Orbit radius        | Camera distance from scene         |
| Thread count        | Number of concurrent frame renders |

Reducing samples per pixel and bounce depth significantly decreases render time.

## Project Structure

```text
.
├── main.cpp
├── camera.h
├── color.h
├── hittable.h
├── hittable_list.h
├── interval.h
├── material.h
├── ray.h
├── rtweekend.h
├── sphere.h
└── vec3.h
```

## Rendering Pipeline

1. Generate the random-spheres scene.
2. Position the camera on a circular orbit.
3. Render each frame using recursive path tracing.
4. Write frames to disk as PPM images.
5. Combine frames into a video using FFmpeg.

## Performance

The renderer uses a simple thread pool and can render up to **8 frames concurrently**, allowing efficient utilization of modern multi-core CPUs.

## Acknowledgments

Built on top of the excellent *Ray Tracing in One Weekend* book series by Peter Shirley, Trevor David Black, and Steve Hollasch.

https://raytracing.github.io/books/RayTracingInOneWeekend.html
