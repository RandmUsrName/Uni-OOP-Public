#pragma once

#include <format>
#include <cmath>
#include <numbers>
#include <tuple>

#include "Sources/pointBase.hpp"

// copying a point with a copy constructor creates a separate point instance, therefore increments _CreatedPointsTotal
// calling origin() also increments the counter
class Point3D: public PointClass {
    private:
        double _X;
        double _Y;
        double _Z;

        static int _CreatedPointsTotal;

        static double _distanceBetweenPoints(double x1, double y1, double z1, double x2, double y2, double z2);

    public:
        Point3D(double X, double Y, double Z);
        Point3D(const Point3D& other);
        Point3D(Point3D&& other) noexcept;
        //~Point2D();

        std::string toString() const override;

        std::string repr() const override;

        double x() const;
        double y() const;
        double z() const;

        void setX(double X);
        void setY(double Y);
        void setZ(double Z);

        double distanceTo(const Point3D& other) const;

        Point3D clone() const;

        static double distanceBetween(double x1, double y1, double z1, double x2, double y2, double z2);
        static double distanceBetween(const std::tuple<double, double, double>& p1, const std::tuple<double, double, double>& p2);

        static Point3D origin();

        static Point3D clone(const Point3D& point);

        static Point3D fromPolar(double r, double thetaEuler, double phiEuler);

        static int getCreatedPointsTotal();
};