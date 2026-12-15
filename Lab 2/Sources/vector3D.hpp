#pragma once

#include <format>
#include <cmath>
#include <numbers>
#include <tuple>

#include "Sources/point3D.hpp"

// should be noted indexing func parses chars by their ascii value, so integer indexes of 120 (x), 88 (X) and 0 all return object's _X value, etc.
class Vec3D {
    private:
        double _X;
        double _Y;
        double _Z;

    public:
        Vec3D(double X = 0, double Y = 0, double Z = 0);
        Vec3D(const Point3D& p1, const Point3D& p2);
        Vec3D(const Vec3D& other);
        Vec3D(Vec3D&& other) noexcept;

        std::string toString() const;

        std::string repr() const;

        double x() const;
        double y() const;
        double z() const;

        void setX(double X);
        void setY(double Y);
        void setZ(double Z);

        static Vec3D fromPoints(const Point3D& p1, const Point3D& p2);

        double len() const;

        Vec3D crossProduct(const Vec3D& other) const;
        double dotProduct(const Vec3D& other) const;

        bool operator == (const Vec3D& other) const;
        bool operator != (const Vec3D& other) const;
        bool operator < (const Vec3D& other) const;
        bool operator > (const Vec3D& other) const;
        bool operator <= (const Vec3D& other) const;
        bool operator >= (const Vec3D& other) const;

        Vec3D operator + (const Vec3D& other) const;
        Vec3D operator - (const Vec3D& other) const;
        Vec3D operator * (const Vec3D& other) const;
        Vec3D operator / (const Vec3D& other) const;

        Vec3D operator + (double scalar) const;
        Vec3D operator - (double scalar) const;
        Vec3D operator * (double scalar) const;
        Vec3D operator / (double scalar) const;

        friend Vec3D operator + (double s, const Vec3D& vec);
        friend Vec3D operator - (double s, const Vec3D& vec);
        friend Vec3D operator * (double s, const Vec3D& vec);
        friend Vec3D operator / (double s, const Vec3D& vec);

        Vec3D& operator += (const Vec3D& other);
        Vec3D& operator -= (const Vec3D& other);
        Vec3D& operator *= (const Vec3D& other);
        Vec3D& operator /= (const Vec3D& other);

        Vec3D& operator += (double scalar);
        Vec3D& operator -= (double scalar);
        Vec3D& operator *= (double scalar);
        Vec3D& operator /= (double scalar);
        
        // cross product
        Vec3D operator ^ (const Vec3D& other) const;

        double  operator [] (std::size_t idx) const;
        double& operator [] (std::size_t idx);


        // stl compatable iterators, hopefully

        class iterator {
            private:
                double* _ptr;

            public:
                using iterator_category = std::forward_iterator_tag;
                using value_type = double;
                using difference_type = std::ptrdiff_t;
                using pointer = double*;
                using reference = double&;

                explicit iterator(double* ptr): _ptr(ptr) {}

                double& operator * () const {return *_ptr;}
                double* operator -> () const {return _ptr;}

                iterator& operator ++ () {++_ptr; return *this;}
                iterator operator ++ (int) {iterator tmp = *this; ++_ptr; return tmp;}

                bool operator == (const iterator& other) const {return _ptr == other._ptr;}
                bool operator != (const iterator& other) const {return _ptr != other._ptr;}
        };

        class const_iterator {
            private:
                const double* _ptr;

            public:
                using iterator_category = std::forward_iterator_tag;
                using value_type = double;
                using difference_type = std::ptrdiff_t;
                using pointer = double*;
                using reference = double&;

                explicit const_iterator(const double* ptr): _ptr(ptr) {}

                const double& operator * () const {return *_ptr;}
                const double* operator -> () const {return _ptr;}

                const_iterator& operator ++ () {++_ptr; return *this;}
                const_iterator operator ++ (int) {const_iterator tmp = *this; ++_ptr; return tmp;}

                bool operator == (const const_iterator& other) const {return _ptr == other._ptr;}
                bool operator != (const const_iterator& other) const {return _ptr != other._ptr;}
        };

        iterator begin() {return iterator(&_X);}
        iterator end() {return iterator(&_X + 3);}
        const_iterator begin() const {return const_iterator(&_X);}
        const_iterator end() const {return const_iterator(&_X + 3);}
        const_iterator cbegin() const {return const_iterator(&_X);}
        const_iterator cend() const {return const_iterator(&_X + 3);}
};