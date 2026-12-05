#include "rtweekend.h"

#include "camera.h"
#include "hittable.h"
#include "interval.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"

//#include <fstream>

int main() {

    //hittable_list world;

    //auto ground_material = make_shared<lambertian>(color(0.3, 0.7, 0.3));
    //world.add(make_shared<sphere>(point3(0,-1000,0), 1000, ground_material));

    //auto diffuse_material = make_shared<lambertian>(color(0.3, 0.3, 1.0));
    //world.add(make_shared<sphere>(point3(-1,1,0), 1.0, diffuse_material));
    //world.add(make_shared<sphere>(point3( 1,1,0), 1.0, diffuse_material));

    ////auto metal_material = make_shared<metal>(color(0.5, 0.5, 0.5), 0.0);
    ////world.add(make_shared<sphere>(point3(-1,1,0), 1.0, metal_material));
    ////world.add(make_shared<sphere>(point3( 1,1,0), 1.0, metal_material));

    //auto red_metal_material = make_shared<metal>(color(1.0, 0.3, 0.3), 0.0);


    //auto water_material   = make_shared<dielectric>(1.333);
    //auto glass_material   = make_shared<dielectric>(1.5);
    //auto diamond_material = make_shared<dielectric>(2.41);
    //world.add(make_shared<sphere>(point3(-0.75, 1, -1.5), 0.5 , diamond_material));
    //world.add(make_shared<sphere>(point3(-1.5 , 1, -1  ), 0.75, red_metal_material));
    //world.add(make_shared<sphere>(point3( 0.75, 1, -1.5), 0.5 , diamond_material));
    //world.add(make_shared<sphere>(point3( 1.5 , 1, -1  ), 0.75, red_metal_material));

    ////auto material_ground = make_shared<lambertian>(color(0.8, 0.8, 0.0));
    ////auto material_center = make_shared<lambertian>(color(0.1, 0.2, 0.5));
    ////auto material_left   = make_shared<dielectric>(1.5);
    ////auto material_bubble = make_shared<dielectric>(1.00 / 1.50);
    ////auto material_right  = make_shared<metal>(color(0.8, 0.6, 0.2), 1.0);

    ////world.add(make_shared<sphere>(point3( 0.0, -100.5, -1.0), 100.0, material_ground));
    ////world.add(make_shared<sphere>(point3( 0.0,    0.0, -1.2),   0.5, material_center));
    ////world.add(make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.5, material_left));
    ////world.add(make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.4, material_bubble));
    ////world.add(make_shared<sphere>(point3( 1.0,    0.0, -1.0),   0.5, material_right));

    //camera cam;

    //cam.aspect_ratio      = 16.0 / 9.0;
    //cam.image_width       = 1200;
    //cam.samples_per_pixel = 100;
    //cam.max_depth         = 50;

    //cam.vfov     = 10;
    //cam.lookfrom = point3(0,1,-10);
    //cam.lookat   = point3(0,1,0);
    //cam.vup      = vec3(0,1,0);

    //cam.defocus_angle = 10.0;
    //cam.focus_dist    = 8.5;

    //cam.render(world);

    // Above this is for other renders I was trying.
    // Below is the actual render for the book cover:
    // For the sake of this demo, samples per pixel (for the amount of sample rays cast per pixel) is 10. Actual render I'll include is 500
    hittable_list world;

    auto ground_material = make_shared<lambertian>(color(0.5, 0.5, 0.5));
    world.add(make_shared<sphere>(point3(0, -1000, 0), 1000, ground_material));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = random_double();
            point3 center(a + 0.9 * random_double(), 0.2, b + 0.9 * random_double());

            if ((center - point3(4, 0.2, 0)).length() > 0.9) {
                shared_ptr<material> sphere_material;

                if (choose_mat < 0.8) {
                    // diffuse
                    auto albedo = color::random() * color::random();
                    sphere_material = make_shared<lambertian>(albedo);
                    world.add(make_shared<sphere>(center, 0.2, sphere_material));
                }
                else if (choose_mat < 0.95) {
                    // metal
                    auto albedo = color::random(0.5, 1);
                    auto fuzz = random_double(0, 0.5);
                    sphere_material = make_shared<metal>(albedo, fuzz);
                    world.add(make_shared<sphere>(center, 0.2, sphere_material));
                }
                else {
                    // glass
                    sphere_material = make_shared<dielectric>(1.5);
                    world.add(make_shared<sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = make_shared<dielectric>(1.5);
    world.add(make_shared<sphere>(point3(0, 1, 0), 1.0, material1));

    auto material2 = make_shared<lambertian>(color(0.4, 0.2, 0.1));
    world.add(make_shared<sphere>(point3(-4, 1, 0), 1.0, material2));

    auto material3 = make_shared<metal>(color(0.7, 0.6, 0.5), 0.0);
    world.add(make_shared<sphere>(point3(4, 1, 0), 1.0, material3));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1200;
    cam.samples_per_pixel = 1;
    cam.max_depth = 1;

    cam.vfov = 20;
    cam.lookfrom = point3(13, 2, 3);
    cam.lookat = point3(0, 0, 0);
    cam.vup = vec3(0, 1, 0);

    cam.defocus_angle = 0.6;
    cam.focus_dist = 10.0;

    cam.render(world);

    return EXIT_SUCCESS;
}