#include"Circle.hpp"
#include<cmath>
bool Circle::operator==(const Circle& r_C) const
{
    double e = 1e-9;// эпсилoн = |a-b|<e для float 1e-5
    return (fabs(radius - r_C.radius) < e &&
            fabs(center.x - r_C.center.x) < e &&
            fabs(center.y - r_C.center.y) < e);

}

bool Circle::operator<=(const Circle& r_C) const
{
    if (radius*radius <= r_C.radius*r_C.radius)
    {
        return true;
    }
    return false;
}

bool Circle::operator>=(const Circle& r_C) const
{
    if (radius*radius >= r_C.radius*r_C.radius)
    {
        return true;
    }
    return false;
}

bool Circle::operator<(const Circle& r_C) const
{
    if (radius*radius < r_C.radius*r_C.radius)
    {
        return true;
    }
    return false;
}