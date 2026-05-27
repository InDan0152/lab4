#include <stdlib.h>
#include <iostream>

class List;
class Point 
{
    double x;      // Абцисса центра окружности
    double y;      // Ордината центра окружности

    public:
    Point(): x(0.0), y(0.0) {};
    Point(double x, double y): x(x), y(y) {};
    friend class Circle;
    
    friend std::ostream& operator<<(std::ostream& out, const List& l);
    friend std::istream& operator>>(std::istream& in, List& l);
};

class Circle
{
    Point center;   //Центр окружности
    double radius;     //Радиус окружности

    public:
    Circle(): radius(0.0) {}
    Circle(double radius): radius(radius){}
    Circle(double radius, double x, double y): radius(radius)
    {
    center.x=x;
    center.y=y;
    }
    double getRadius(){ return radius;}

    bool operator==(const Circle& l_C) const; 
    bool operator<=(const Circle& r_C) const;
    bool operator>=(const Circle& r_C) const;
    bool operator<(const Circle& r_C) const;
    
    friend std::ostream& operator<<(std::ostream& out, const List& l);
    friend std::istream& operator>>(std::istream& in, List& l);
};