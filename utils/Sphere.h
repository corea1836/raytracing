
#ifndef SPHERE_H
#define SPHERE_H
#include <cmath>

#include "Hittable.h"

class Sphere : public Hittable
{
public:
    Sphere(const Point3& center, double radius)
        : mCenter(center)
        , mRadius(fmax(0.0, radius))
    {
    }

    bool Hit(
        const Ray& ray,
        const Interval& rayT,
        HitRecord& hitRecord
    ) const override
    {
        Vec3 originToCenter = mCenter - ray.Origin();

        auto a = ray.Direction().LengthSqaured();
        auto h = Dot(ray.Direction(), originToCenter);
        auto c = originToCenter.LengthSqaured() - mRadius * mRadius;

        auto discriminant = h * h - a * c;
        if (discriminant < 0.0)
        {
            return false;
        }

        auto squareRootDiscriminant = std::sqrt(discriminant);

        auto root = (h - squareRootDiscriminant) / a;
        if (!rayT.Surrounds(root))
        {
            root = (h + squareRootDiscriminant) / a;
            if (!rayT.Surrounds(root))
            {
                return false;
            }
        }

        hitRecord.T =  root;
        hitRecord.P = ray.At(hitRecord.T);

        Vec3 outwardNormal = (hitRecord.P - mCenter) / mRadius;
        hitRecord.SetFaceNormal(ray, outwardNormal);

        return true;
    }
private:
    Point3 mCenter;
    double mRadius;
};

#endif //SPHERE_H
