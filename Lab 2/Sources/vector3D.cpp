#include "Sources/vector3D.hpp"

Vec3D::Vec3D(double X, double Y, double Z): _X(X), _Y(Y),_Z(Z) {};
Vec3D::Vec3D(const Point3D& p1, const Point3D& p2) {
    _X = p2.x() - p1.x();
    _Y = p2.y() - p1.y();
    _Z = p2.z() - p1.z();
};
Vec3D::Vec3D(const Vec3D& other): _X(other._X), _Y(other._Y), _Z(other._Z) {};
Vec3D::Vec3D(Vec3D&& other) noexcept : _X(other._X), _Y(other._Y), _Z(other._Z) {other._X = 0.0; other._Y = 0.0; other._Z = 0.0;};

double Vec3D::x() const {return _X;}
double Vec3D::y() const {return _Y;}
double Vec3D::z() const {return _Z;}

void Vec3D::setX(double X) {_X = X;}
void Vec3D::setY(double Y) {_Y = Y;}
void Vec3D::setZ(double Z) {_Z = Z;}

std::string Vec3D::toString() const {return std::format("({:.2f}, {:.2f}, {:.2f})", _X, _Y, _Z);}
std::string Vec3D::repr() const {return std::format("Vector3D(x={:.2f}, y={:.2f}, z={:.2f})", _X, _Y, _Z);}

Vec3D Vec3D::fromPoints(const Point3D& p1, const Point3D& p2) {return Vec3D(p1, p2);}

double Vec3D::len() const {return std::sqrt(_X*_X + _Y*_Y + _Z*_Z);}

Vec3D Vec3D::crossProduct(const Vec3D& other) const {return Vec3D(_Y * other._Z - _Z * other._Y, _Z * other._X - _X * other._Z, _X * other._Y - _Y * other._X);}
double Vec3D::dotProduct(const Vec3D& other) const {return _X * other._X + _Y * other._Y + _Z * other._Z;}

bool Vec3D::operator == (const Vec3D& other) const {return _X == other._X && _Y == other._Y && _Z == other._Z;}
bool Vec3D::operator != (const Vec3D& other) const {return !(_X == other._X && _Y == other._Y && _Z == other._Z);}
bool Vec3D::operator < (const Vec3D& other) const {return len() < other.len();}
bool Vec3D::operator > (const Vec3D& other) const {return len() > other.len();}
bool Vec3D::operator <= (const Vec3D& other) const {return len() <= other.len();}
bool Vec3D::operator >= (const Vec3D& other) const {return len() >= other.len();}

Vec3D Vec3D::operator + (const Vec3D& other) const {return Vec3D(_X + other._X, _Y + other._Y, _Z + other._Z);}
Vec3D Vec3D::operator - (const Vec3D& other) const {return Vec3D(_X - other._X, _Y - other._Y, _Z - other._Z);}
Vec3D Vec3D::operator * (const Vec3D& other) const {return Vec3D(_X * other._X, _Y * other._Y, _Z * other._Z);}
Vec3D Vec3D::operator / (const Vec3D& other) const {
    if (other._X == 0 || other._Y == 0 || other._Z == 0) {throw std::runtime_error("Zero division error");}
    return Vec3D(_X / other._X, _Y / other._Y, _Z / other._Z);
}

Vec3D Vec3D::operator + (double scalar) const {return Vec3D(_X + scalar, _Y + scalar, _Z + scalar);}
Vec3D Vec3D::operator - (double scalar) const {return Vec3D(_X - scalar, _Y - scalar, _Z - scalar);}
Vec3D Vec3D::operator * (double scalar) const {return Vec3D(_X * scalar, _Y * scalar, _Z * scalar);}
Vec3D Vec3D::operator / (double scalar) const {
    if (scalar == 0) {throw std::runtime_error("Zero division error");}
    return Vec3D(_X / scalar, _Y / scalar, _Z / scalar);
}

Vec3D operator + (double scalar, const Vec3D& vec) {return vec + scalar;}
Vec3D operator - (double scalar, const Vec3D& vec) {return Vec3D(scalar - vec.x(), scalar - vec.y(), scalar - vec.z());}
Vec3D operator * (double scalar, const Vec3D& vec) {return vec * scalar;}
Vec3D operator / (double scalar, const Vec3D& vec) {
    if (vec._X == 0 || vec._Y == 0 || vec._Z == 0) {throw std::runtime_error("Zero division error");}
    return Vec3D(scalar / vec._X, scalar / vec._Y, scalar / vec._Z);
}

Vec3D& Vec3D::operator += (const Vec3D& other) {_X += other._X; _Y += other._Y; _Z += other._Z; return *this;}
Vec3D& Vec3D::operator -= (const Vec3D& other) {_X -= other._X; _Y -= other._Y; _Z -= other._Z; return *this;}
Vec3D& Vec3D::operator *= (const Vec3D& other) {_X *= other._X; _Y *= other._Y; _Z *= other._Z; return *this;}
Vec3D& Vec3D::operator /= (const Vec3D& other) {
    if (other._X == 0 || other._Y == 0 || other._Z == 0) {throw std::runtime_error("Zero division error");}
    _X /= other._X; _Y /= other._Y; _Z /= other._Z;
    return *this;
}

Vec3D& Vec3D::operator += (double scalar) {_X += scalar; _Y += scalar; _Z += scalar; return *this;}
Vec3D& Vec3D::operator -= (double scalar) {_X -= scalar; _Y -= scalar; _Z -= scalar; return *this;}
Vec3D& Vec3D::operator *= (double scalar) {_X *= scalar; _Y *= scalar; _Z *= scalar; return *this;}
Vec3D& Vec3D::operator /= (double scalar) {
    if (scalar == 0) {throw std::runtime_error("Zero division error");}
    _X /= scalar; _Y /= scalar; _Z /= scalar;
    return *this;
}

Vec3D Vec3D::operator ^ (const Vec3D& other) const {return crossProduct(other);}

double Vec3D::operator [] (std::size_t idx) const {
    switch (idx) {
        case 0 : case 'x': case 'X': return _X;
        case 1 : case 'y': case 'Y': return _Y;
        case 2 : case 'z': case 'Z': return _Z;
        default: throw std::invalid_argument("Index error");
    }
}

double& Vec3D::operator [] (std::size_t idx) {
    switch (idx) {
        case 0 : case 'x': case 'X': return _X;
        case 1 : case 'y': case 'Y': return _Y;
        case 2 : case 'z': case 'Z': return _Z;
        default: throw std::invalid_argument("Index error");
    }
}


