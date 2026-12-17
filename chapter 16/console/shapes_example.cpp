#include <iostream>
#include <vector>
#include <memory>
#include <string>

// Abstract base class: you cannot make a plain Shape, only things that ARE shapes.
class Shape
{
public:
    virtual ~Shape() = default;               // virtual destructor - essential
    virtual double area() const = 0;          // pure virtual -> Shape is abstract
    virtual std::string name() const = 0;
};

class Circle : public Shape
{
    double m_Radius;
public:
    Circle(double r) : m_Radius(r) {}
    double area() const override { return 3.14159 * m_Radius * m_Radius; }
    std::string name() const override { return "Circle"; }
};

class Square : public Shape
{
    double m_Side;
public:
    Square(double s) : m_Side(s) {}
    double area() const override { return m_Side * m_Side; }
    std::string name() const override { return "Square"; }
};

int main()
{
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2.0));
    shapes.push_back(std::make_unique<Square>(3.0));

    for (const auto& shape : shapes)
    {
        std::cout << shape->name() << " area = " << shape->area() << "\n";
    }
    return 0;
}
