#ifndef MATERIAL_H
#define MATERIAL_H

#include "hittable.h"

class material{
    public:
        virtual ~material()=default;

        virtual bool scatter(const ray& /*r_in*/, const hit_record& /*rec*/, colour& /*attenuation*/, ray& /*scattered*/) const{
            return false;
        }
};

class lambertian: public material {
    public:
        lambertian(const colour& albedo) : albedo(albedo){};

        bool scatter(const ray& /*r_in*/, const hit_record& rec, colour& attenuation, ray& scattered)
        const override{
            auto scatter_direction = rec.normal +random_unit_vector();
            if (scatter_direction.near_zero()){
                scatter_direction = rec.normal;
            }
            scattered = ray (rec.p, scatter_direction);
            attenuation = albedo;
            return true;
        };

    private:
        colour albedo;
};

class metal: public material{
    public:
        metal(const colour& albedo, double fuzz): albedo(albedo), fuzz(fuzz<1?fuzz: 1){};

        bool scatter(const ray& r_in, const hit_record& rec, colour& attenuation, ray& scattered)
        const override{
            vec3 reflected = reflect(r_in.direction(), rec.normal);
            reflected= unit_vector(reflected) + (fuzz * random_unit_vector());
            scattered = ray(rec.p, reflected);
            attenuation = albedo;
            return (dot(scattered.direction(), rec.normal)>0);
        }
    private:
        colour albedo;
        double fuzz;
};

class dielectric: public material{
    public:
        dielectric(double refraction_index): refraction_index(refraction_index){};
        bool scatter(const ray& r_in, const hit_record& rec, colour& attenuation, ray& scattered)
        const override{
            attenuation=colour(1.0,1.0,1.0);
            double ri = rec.front_face ? (1.0/refraction_index): refraction_index;
            vec3 unit_direction = unit_vector(r_in.direction());
            double cos = std::fmin(dot(-unit_direction,rec.normal),1.0);
            double sin = std::sqrt(1.0-cos*cos);
            bool reflected=false;
            if (ri * sin > 1){
                reflected =true;
            }
            vec3 direction = (reflected || reflectance(cos, ri) > random_double()) ? reflect(unit_direction, rec.normal) : refract(unit_direction, rec.normal, ri);
            scattered = ray(rec.p, direction); 
            return true;

        }

    private:
        double refraction_index;
        static double reflectance(double cos, double ri){
            auto r0 = (1.0-ri)/(1.0+ri);
            r0 = r0*r0;
            return r0 + (1.0-r0)*std::pow((1-cos),5);
        }

};

#endif