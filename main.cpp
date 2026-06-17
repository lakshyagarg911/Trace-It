#include <complex>

#include "interval.h"
#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"
#include <fstream>
#include "camera.h"

#include "material.h"
#include <thread>
#include <vector>


void render_frame(int i, int number_frames, const hittable_list& world) {
    // have to generate a distinct camera for each frame, so that threading is possible.
    camera cam;
    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 1080;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 40;
    cam.vfov              = 20;

    // Generate coordinates from frame number. Due to the expanse of mini balls, had to change the radius from 5 to 13.5
    double theta = 2 * pi * i / number_frames;
    cam.lookfrom = point3(13.5 * std::cos(theta), 2, 13.5 * std::sin(theta));
    cam.lookat   = point3(0, 1, 0);
    cam.vup      = vec3(0, 1, 0);

    // generate file name with padded 0
    char fname[32];
    std::sprintf(fname, "frames/frame%03d.ppm", i);
    std::string fpath = fname;


    std::ofstream outputFile(fpath);
    std::cout << "Starting " << fpath << "\n";
    cam.render(world, outputFile);
    outputFile.close();

    std::cout << "Done " << fpath << "\n";
}

int main() {
    hittable_list world;

    auto ground_material = make_shared<lambertian>(color(0.5, 0.5, 0.5));
    world.add(make_shared<sphere>(point3(0,-1000,0), 1000, ground_material));
    std::vector<std::thread> threads;

    // generates small balls
    for (int a = -5; a < 5; a++) {
        for (int b = -5; b < 5; b++) {
            auto choose_mat = random_double();

            // generates centers in the form of a grid, with small variation.
            point3 center(a + 0.9 * random_double(), 0.2, b + 0.9 * random_double());

            // Avoids complete overlap of the small bubble with the big glass sphere. Should have set the value bigger, but realized this after rendering.
            if ((center - point3(4, 0.2, 0)).length() > 0.9) {
                shared_ptr<material> sphere_material;

                if (choose_mat < 0.8) {
                    // diffuse
                    auto albedo = color::random() * color::random();
                    sphere_material = make_shared<lambertian>(albedo);
                    world.add(make_shared<sphere>(center, 0.2, sphere_material));

                } else if (choose_mat < 0.95) {
                    // metal
                    auto albedo = color::random(0.5, 1);
                    auto fuzz = random_double(0, 0.5);
                    sphere_material = make_shared<metal>(albedo, fuzz);
                    world.add(make_shared<sphere>(center, 0.2, sphere_material));

                } else {
                    // glass
                    sphere_material = make_shared<dielectric>(1.5);
                    world.add(make_shared<sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material_1   = make_shared<dielectric>(1.50);
    auto material_bubble = make_shared<dielectric>(1.00 / 1.50);

    world.add(make_shared<sphere>(point3(0, 1, 0), 1.0, material_1));
    world.add(make_shared<sphere>(point3(0, 1, 0), 0.95, material_bubble));

    auto material2 = make_shared<lambertian>(color(0.4, 0.2, 0.1));
    world.add(make_shared<sphere>(point3(-4, 1, 0), 1.0, material2));

    auto material3 = make_shared<metal>(color(0.7, 0.6, 0.5), 0.0);
    world.add(make_shared<sphere>(point3(4, 1, 0), 1.0, material3));

    int number_frames = 250;

    // implementing multi threading
    std::vector<std::thread> thread_pool;

    for (int i = 1; i <= number_frames; ++i) {
        if (thread_pool.size() >= 8) {

            for (auto& t : thread_pool) t.join();            // this line waits for the current threads to complete.
            thread_pool.clear();  // Empty the thread pool to accommodate for more
        }

        // creates new thread
        thread_pool.emplace_back(render_frame, i, number_frames, std::ref(world));
    }

    for (auto& t : thread_pool) t.join();

}
