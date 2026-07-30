#pragma once

#include "hittable.h"
#include "vec3.h"

class sphere : public hittable
{
public:
	sphere(const point3& center, double radius) 
		:center(center), radius(std::fmax(0, radius))
	{ }

	bool hit(const ray& r, double ray_tmin, double ray_tmax, hit_record& rec) const override
	{
		vec3 oc = center - r.origin();
		auto a = r.direction().length_squared();		 // d * d
		auto h = dot(r.direction(), oc);				 // d*(C-Q)
		auto c = oc.length_squared() - radius * radius;  // (C-Q)*(C-Q) - r^2;

		auto discriminant = h * h - a * c;
		if (discriminant < 0)
			return false;

		auto sqrtd = std::sqrt(discriminant);

		// Find the nearest root that lines in the acceptable range.
		auto root = (h - sqrtd) / a;    // 가까운 교차점을 먼저 계산
		if (root <= ray_tmin || ray_tmax <= root)	// 범위 밖이면
		{
			root = (h + sqrtd) / a;					// 먼 쪽 교차점을 계산
			if (root <= ray_tmin || ray_tmax <= root)	// 범위 밖이면 false
				return false;
		}

		rec.t = root;
		rec.p = r.at(rec.t);

		vec3 outward_normal = (rec.p - center) / radius;
		rec.set_face_normal(r, outward_normal);
		rec.normal = (rec.p - center) / radius;

		return true;
	}

private:
	point3 center;
	double radius;
};
