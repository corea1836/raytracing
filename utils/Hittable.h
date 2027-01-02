
#ifndef HITTABLE_H
#define HITTABLE_H
#include "Interval.h"
#include "Ray.h"
#include "Vector3.h"

class Material;

class HitRecord
{
public:
    void SetFaceNormal(const Ray& r, const Vec3& outwardNormal)
    {
        bFrontFace = Dot(r.Direction(), outwardNormal) < 0;
        Normal = bFrontFace ? outwardNormal : -outwardNormal;
    }

    Point3 P;
    Vec3 Normal;
    std::shared_ptr<Material> material;
    double T;
    bool bFrontFace;
};

class Hittable
{
public:
    virtual ~Hittable() = default;

    virtual bool Hit(
        const Ray& r,
        const Interval& rayT,
        HitRecord& hitRecord
    ) const = 0;
};

#endif //HITTABLE_H
