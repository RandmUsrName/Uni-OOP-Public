#include "Sources/point3D.hpp"
#include <iostream>

int Point3D::_CreatedPointsTotal = 0;

double Point3D::_distanceBetweenPoints(double x1, double y1, double z1, double x2, double y2, double z2) {
    double dx = x1 - x2;
    double dy = y1 - y2;
    double dz = z1 - z2;
    return std::sqrt(dx*dx + dy*dy + dz*dz);
}

Point3D::Point3D(double X, double Y, double Z) : _X(X), _Y(Y), _Z(Z) {_CreatedPointsTotal++;}
Point3D::Point3D(const Point3D& other) : _X(other._X), _Y(other._Y), _Z(other._Z) {_CreatedPointsTotal++;}
Point3D::Point3D(Point3D&& other) noexcept : _X(other._X), _Y(other._Y), _Z(other._Z) {other._X = 0.0; other._Y = 0.0; other._Z = 0.0;}

double Point3D::x() const {return _X;}
double Point3D::y() const {return _Y;}
double Point3D::z() const {return _Z;}

void Point3D::setX(double X) {_X = X;}
void Point3D::setY(double Y) {_Y = Y;}
void Point3D::setZ(double Z) {_Z = Z;}

std::string Point3D::toString() const {return std::format("({:.2f}, {:.2f}, {:.2f})", _X, _Y, _Z);}
std::string Point3D::repr() const {return std::format("Point3D(x={:.2f}, y={:.2f}, z={:.2f})", _X, _Y, _Z);}

double Point3D::distanceTo(const Point3D& other) const {
    return _distanceBetweenPoints(_X, _Y, _Z, other._X, other._Y, other._Z);
}

Point3D Point3D::origin() {return Point3D(0.0, 0.0, 0.0);}

Point3D Point3D::clone() const {return Point3D(*this);}
Point3D Point3D::clone(const Point3D& point) {return Point3D(point);}

Point3D Point3D::fromPolar(double r, double thetaEuler, double phiEuler) {
    double thetaRad = thetaEuler * std::numbers::pi / 180;
    double phiRad = phiEuler * std::numbers::pi / 180;

    double x = r * std::cos(thetaRad) * std::cos(phiRad);
    double y = r * std::sin(thetaRad) * std::cos(phiRad);
    double z = r * std::sin(phiRad);

    return Point3D(x, y, z);
};  

double Point3D::distanceBetween(double x1, double y1, double z1, double x2, double y2, double z2) {return _distanceBetweenPoints(x1, y1, z1, x2, y2, z2);}

double Point3D::distanceBetween(const std::tuple<double, double, double>& p1, const std::tuple<double, double, double>& p2) {
    return _distanceBetweenPoints(std::get<0>(p1), std::get<1>(p1), std::get<2>(p1), std::get<0>(p2), std::get<1>(p2), std::get<2>(p2));
}

int Point3D::getCreatedPointsTotal() {return _CreatedPointsTotal;}