#include <iostream>
#include <cassert>


class Vector2D {
private:
    double x, y;

public:
    explicit Vector2D(const double x=0, const double y=0) : x(x), y(y) {}

   [[nodiscard]] double getX() const { return x; }
   [[nodiscard]] double getY() const { return y; }

    Vector2D operator+(const Vector2D b) const {
        return Vector2D{this->getX() + b.getX(), this->getY() + b.getY()};
    }

    Vector2D operator-(const Vector2D b) const {
        return Vector2D{this->getX() - b.getX(), this->getY() - b.getY()};
    }

    Vector2D operator+=(const Vector2D b) {
        this->x += b.getX();
        this->y += b.getY();
        return *this;
    }

    Vector2D operator-=(const Vector2D b) {
        this->x -= b.getX();
        this->y -= b.getY();
        return *this;
    }

    Vector2D operator*(double scalar) const {
        return Vector2D{this->getX() * scalar, this->getY() * scalar};
    }


    bool operator==(const Vector2D& other) const {
        constexpr double EPS = 1e-9;
        return std::abs(this->getX() - other.getX()) < EPS &&
               std::abs(this->getY() - other.getY()) < EPS;
    }

    void print() const {
        std::cout << x << ", " << y;
    }
};


int main() {
    constexpr double SCALE_FACTOR = 2.0;
    Vector2D a(1, 2);
    Vector2D b(3, -1);

    std::cout << "a = "; a.print(); std::cout << std::endl;
    std::cout << "b = "; b.print(); std::cout << std::endl;

    Vector2D c = a + b;
    std::cout << "c = "; c.print(); std::cout << std::endl;

    Vector2D d = a - b;
    std::cout << "d = "; d.print(); std::cout << std::endl;

    d += b;
    std::cout << "d = "; d.print(); std::cout << std::endl;
    assert(d == a);

    c -= b;
    std::cout << "c = "; c.print(); std::cout << std::endl;
    assert(c == a);

    Vector2D e = a * SCALE_FACTOR;
    std::cout << "e = "; e.print(); std::cout << std::endl;
    assert(e == a * SCALE_FACTOR);

    std::cout << "OK" << std::endl;




    return 0;

}