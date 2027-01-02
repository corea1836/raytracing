#include <iostream>

#include "utils/Camera.h"
#include "utils/Color.h"
#include "utils/HittableList.h"
#include "utils/Ray.h"
#include "utils/RtWeekend.h"
#include "utils/Sphere.h"
#include "utils/Vector3.h"
#include "utils/Hittable.h"
#include "utils/Metal.h"

double HitSphere(const Point3& center, double radius, const Ray& ray)
{
    Vec3 originToCenter = center - ray.Origin();
    auto a = Dot(ray.Direction(), ray.Direction());
    auto b = -2.0 * Dot(ray.Direction(), originToCenter);
    auto c = Dot(originToCenter, originToCenter) - radius * radius;
    auto discriminant = b * b - 4 * a * c;

    if (discriminant < 0.0)
    {
        return -1.0;
    }
    return (-b - sqrt(discriminant)) / (2.0 * a);
}

Color RayColor(const Ray& ray, const Hittable& world)
{
    HitRecord hitRecord;
    if (world.Hit(ray, Interval(0.0, Infinity), hitRecord))
    {
        return 0.5 * (hitRecord.Normal + Color(1.0, 1.0, 1.0));
    }

    Vector3 unitDirection = UnitVector(ray.Direction());
    auto a = 0.5 * (unitDirection.Y() + 1.0);

    return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
    // auto t = HitSphere(Point3(0, 0, -1), 0.5, ray);
    // if (t > 0.0)
    // {
    //     Vec3 surfaceNormal = UnitVector(ray.At(t) - Vec3(0.0, 0.0, -1.0));
    //     return 0.5 * Color(
    //         surfaceNormal.X() + 1.0,
    //         surfaceNormal.Y() + 1.0,
    //         surfaceNormal.Z() + 1.0
    //     );
    // }
    //
    // Vec3 unitDirection = UnitVector(ray.Direction());
    // auto a = 0.5 * (unitDirection.Y() + 1.0);
    //
    // return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
}

int main()
{
    HittableList world;

    auto materialGround = std::make_shared<Lambertian>(Color(0.8, 0.8, 0.0));
    auto materialCenter = std::make_shared<Lambertian>(Color(0.1, 0.2, 0.5));
    auto materialLeft = std::make_shared<Metal>(Color(0.8, 0.8, 0.8), 0.3);
    auto materiaRight = std::make_shared<Metal>(Color(0.8, 0.6, 0.2), 1.0);

    world.Add(std::make_shared<Sphere>(Point3(0.0, -100.5, -1.0), 100.0, materialGround));
    world.Add(std::make_shared<Sphere>(Point3(0.0, 0.0, -1.2), 0.5, materialCenter));
    world.Add(std::make_shared<Sphere>(Point3(-1.0, 0.0, -1.0), 0.5, materialLeft));
    world.Add(std::make_shared<Sphere>(Point3(1.0, 0.0, -1.0), 0.5, materiaRight));

    Camera camera;

    camera.aspectRatio = 16.0 / 9.0;
    camera.imageWidth = 400;
    camera.samplesPerPixel = 100;
    camera.maxDepth = 50;

    camera.Render(world);
}
