#ifndef SPHERE_H
#define SPHERE_H
#include "utils.h"
#include "hittable.h"
#include "material.h"
class sphere: public hittable{
    public:
        sphere(const point3& center, double radius, shared_ptr<material> mat) : center(center), radius(std::max(0.0,radius)), mat(mat){
        }
        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
        vec3 oc = center - r.origin();
        auto a = r.direction().length_squared();
        auto h = dot(r.direction(), oc);
        auto c = oc.length_squared() - radius*radius;

        auto discriminant = h*h - a*c;
        if (discriminant < 0){
            return false;
        }
        auto sqrtd = std::sqrt(discriminant);

        auto root = (h-sqrtd)/a;
        if (!ray_t.surronds(root)){
            root = (h+sqrtd)/a;
            if (!ray_t.surronds(root)){
                return false;
            }
        }
        rec.t = root;
        rec.p = r.at(root);
        rec.set_normal_face((rec.p - center)/radius, r);
        rec.mat =mat;
        return true;
        }


    private:
        vec3 center;
        double radius;
        shared_ptr<material> mat;
};
#endif