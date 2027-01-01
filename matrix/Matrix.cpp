// Copyright (C) 2017 Fassio Blatter
// GNU Lesser General Public License, version 2.1

#include "stopeight-clibs-matrix/Matrix.h"
#include "stopeight-clibs/shared_types.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>
// #include "GLPlatform.h"

// not available on windows:
#ifndef M_PI
#define M_PI 3.14159265358979323846264338327950288
#endif

template <typename T, typename tf>
Vector2D<T, tf>::Vector2D(const T a, const T b)
{
    x = a;
    y = b;
}
template Vector2D<double>::Vector2D(const double, const double);
template Vector2D<float>::Vector2D(const float, const float);

template <typename Container, typename tf>
Vectors<Container, tf>::Vectors()
    : Container()
{
}
// todo span
template Vectors<std::vector<sp::timecode<float>>>::Vectors();
template Vectors<std::vector<sp::timecode<double>>>::Vectors();
// Hack: external dependency
template Vectors<std::vector<Vector2D<float>>>::Vectors();
template Vectors<std::vector<Vector2D<double>>>::Vectors();

template <typename Container, typename tf>
Vectors<Container, tf>::Vectors(const Container& other)
    : Container(other)
{
    //	int test = 5/0;
    //	*this = Vectors<Container,tf>();//other;
}
// todo span
template Vectors<std::vector<sp::timecode<float>>>::Vectors(const std::vector<sp::timecode<float>>& other);
template Vectors<std::vector<sp::timecode<double>>>::Vectors(const std::vector<sp::timecode<double>>& other);
template <typename Container, typename tf>
Vectors<Container, tf>::Vectors(Container&& other)
    : Container { std::move(other) }
{
    // Vectors<Container,tf> temp = std::move(other);
    //*this = temp;
    //*this = static_cast<Container>(other);
    //*this = std::move(other);
}
// todo span
template Vectors<std::vector<sp::timecode<float>>>::Vectors(std::vector<sp::timecode<float>>&& other);
template Vectors<std::vector<sp::timecode<double>>>::Vectors(std::vector<sp::timecode<double>>&& other);
template <typename Container, typename tf>
Vectors<Container, tf>& Vectors<Container, tf>::operator=(Container&& other)
{
    // Vectors<Container,tf> temp = std::move(other);
    Container::operator=(std::move(other));
    return *this;
}
// todo span
template Vectors<std::vector<sp::timecode<float>>>& Vectors<std::vector<sp::timecode<float>>>::operator=(std::vector<sp::timecode<float>>&& other);
template Vectors<std::vector<sp::timecode<double>>>& Vectors<std::vector<sp::timecode<double>>>::operator=(std::vector<sp::timecode<double>>&& other);

// propagating: par
template <typename Container, typename tf>
void Vectors<Container, tf>::apply(Stack2d<Container>& stack)
{
    auto& me = *this;
    auto first = std::find_if(std::begin(stack), std::end(stack), [](Matrix2d<Container>& m) { return !m.isSingular(); });
    if (first != std::end(stack)) {
#if DEVELOPMENT
        if (*first == Matrix<Container>::identity())
            throw std::logic_error("multiplying identity matrix has performance penalty. Check before adding to stack.");
#endif
        Matrix2d<Container> all = *first;
        std::for_each(++first, std::end(stack), [&all](Matrix2d<Container>& m) {
#if DEVELOPMENT
            if (m == Matrix<Container>::identity())
                throw std::logic_error("multiplying identity matrix has performance penalty. Check before adding to stack.");
#endif
            if (!m.isSingular())
                all = Matrix2d<Container>::mul(all, m);
        });
        all.apply2(me);
    }
}
template void Vectors<std::vector<Vector2D<float>>>::apply(Stack2d<std::vector<Vector2D<float>>>& stack);
template void Vectors<std::vector<Vector2D<double>>>::apply(Stack2d<std::vector<Vector2D<double>>>& stack);
// todo span
template void Vectors<std::vector<sp::timecode<float>>>::apply(Stack2d<std::vector<sp::timecode<float>>>& stack);
template void Vectors<std::vector<sp::timecode<double>>>::apply(Stack2d<std::vector<sp::timecode<double>>>& stack);

/* Row Major 2D*/
template <typename Container>
Matrix2d<Container>::Matrix2d(T x1, T x2, T x3, T y1, T y2, T y3, T z1, T z2, T z3)
{
    elems[0] = x1;
    elems[1] = x2;
    elems[2] = x3;
    elems[3] = y1;
    elems[4] = y2;
    elems[5] = y3;
    elems[6] = z1;
    elems[7] = z2;
    elems[8] = z3;
}
template Matrix2d<std::vector<Vector2D<float>>>::Matrix2d(float x1, float x2, float x3, float y1,
    float y2, float y3, float z1, float z2, float z3);
template Matrix2d<std::vector<Vector2D<double>>>::Matrix2d(double x1, double x2, double x3, double y1,
    double y2, double y3, double z1, double z2, double z3);
// todo span
template Matrix2d<std::vector<sp::timecode<float>>>::Matrix2d(float x1, float x2, float x3, float y1,
    float y2, float y3, float z1, float z2, float z3);
template Matrix2d<std::vector<sp::timecode<double>>>::Matrix2d(double x1, double x2, double x3, double y1,
    double y2, double y3, double z1, double z2, double z3);

template <typename Container>
std::array<typename Container::value_type::value_type, 9>* Matrix2d<Container>::data()
{
    return &elems;
}
template std::array<double, 9>* Matrix2d<std::vector<Vector2D<double>>>::data();
template std::array<float, 9>* Matrix2d<std::vector<Vector2D<float>>>::data();
// todo span
template std::array<double, 9>* Matrix2d<std::vector<sp::timecode<double>>>::data();
template std::array<float, 9>* Matrix2d<std::vector<sp::timecode<float>>>::data();

template <typename Container>
Matrix2d<Container> Matrix2d<Container>::identity()
{
    auto m = Matrix2d<Container> { T(1), T(0), T(0),
        T(0), T(1), T(0),
        T(0), T(0), T(1) };
    return std::move(m);
}
template Matrix2d<std::vector<Vector2D<float>>> Matrix2d<std::vector<Vector2D<float>>>::identity();
template Matrix2d<std::vector<Vector2D<double>>> Matrix2d<std::vector<Vector2D<double>>>::identity();

template <typename Container>
typename Container::value_type::value_type Matrix2d<Container>::det()
{
    auto& e = elems;
    auto det = e[0] * e[4] * e[8] + e[1] * e[5] * e[6] + e[2] * e[3] * e[7] - e[0] * e[5] * e[6] - e[1] * e[3] * e[8] - e[2] * e[4] * e[6];
    return det;
}
template float Matrix2d<std::vector<Vector2D<float>>>::det();
template double Matrix2d<std::vector<Vector2D<double>>>::det();

template <typename Container>
bool Matrix2d<Container>::isSingular()
{
#if DEVELOPMENT
    return (det() == 0);
#else
    return false;
#endif
}

template <typename Container>
Matrix2d<Container> Matrix2d<Container>::scale(T x, T y)
{
    auto m = Matrix2d<Container> { T(x), T(0), T(0),
        T(0), T(y), T(0),
        T(0), T(0), T(1) };
    return std::move(m);
}
template Matrix2d<std::vector<Vector2D<float>>> Matrix2d<std::vector<Vector2D<float>>>::scale(float x, float y);
template Matrix2d<std::vector<Vector2D<double>>> Matrix2d<std::vector<Vector2D<double>>>::scale(double x, double y);
// todo span
template Matrix2d<std::vector<sp::timecode<float>>> Matrix2d<std::vector<sp::timecode<float>>>::scale(float x, float y);
template Matrix2d<std::vector<sp::timecode<double>>> Matrix2d<std::vector<sp::timecode<double>>>::scale(double x, double y);

template <typename Container>
Matrix2d<Container> Matrix2d<Container>::rotate(T deg)
{
    T rad = _degToRad(deg);
    auto m = Matrix2d<Container> { T(cos(rad)), T(-sin(rad)), T(0),
        T(sin(rad)), T(cos(rad)), T(0),
        T(0), T(0), T(1) };
    return std::move(m);
}
template Matrix2d<std::vector<Vector2D<float>>> Matrix2d<std::vector<Vector2D<float>>>::rotate(float deg);
template Matrix2d<std::vector<Vector2D<double>>> Matrix2d<std::vector<Vector2D<double>>>::rotate(double deg);
// todo span
template Matrix2d<std::vector<sp::timecode<float>>> Matrix2d<std::vector<sp::timecode<float>>>::rotate(float deg);
template Matrix2d<std::vector<sp::timecode<double>>> Matrix2d<std::vector<sp::timecode<double>>>::rotate(double deg);

template <typename Container>
Matrix2d<Container> Matrix2d<Container>::translate(T x, T y)
{
    auto m = Matrix2d<Container> { T(1), T(0), T(x),
        T(0), T(1), T(y),
        T(0), T(0), T(1) };
    return std::move(m);
}
template Matrix2d<std::vector<Vector2D<float>>> Matrix2d<std::vector<Vector2D<float>>>::translate(float x, float y);
template Matrix2d<std::vector<Vector2D<double>>> Matrix2d<std::vector<Vector2D<double>>>::translate(double x, double y);

template <typename Container>
double Matrix2d<Container>::_radToDeg(double rad) { return rad * (180.0 / M_PI); } //  pi/rad = 180/x, x(pi/rad)=180, x=180/(pi/rad)
template double Matrix2d<std::vector<Vector2D<float>>>::_radToDeg(double rad);
template double Matrix2d<std::vector<Vector2D<double>>>::_radToDeg(double rad);
template <typename Container>
double Matrix2d<Container>::_degToRad(double deg) { return deg / (180.0 / M_PI); }

template <typename Container>
Matrix2d<Container> Matrix2d<Container>::mul(const Matrix2d<Container> a, const Matrix2d<Container> b)
{
    auto m = Matrix2d<Container> {
        a.elems[0] * b.elems[0] + a.elems[1] * b.elems[3] + a.elems[2] * b.elems[6], // c00
        a.elems[0] * b.elems[1] + a.elems[1] * b.elems[4] + a.elems[2] * b.elems[7], // c01
        a.elems[0] * b.elems[2] + a.elems[1] * b.elems[5] + a.elems[2] * b.elems[8], // c02
        a.elems[3] * b.elems[0] + a.elems[4] * b.elems[3] + a.elems[5] * b.elems[6], // c10
        a.elems[3] * b.elems[1] + a.elems[4] * b.elems[4] + a.elems[5] * b.elems[7], // c11
        a.elems[3] * b.elems[2] + a.elems[4] * b.elems[5] + a.elems[5] * b.elems[8], // c12
        a.elems[6] * b.elems[0] + a.elems[7] * b.elems[3] + a.elems[8] * b.elems[6], // c20
        a.elems[6] * b.elems[1] + a.elems[7] * b.elems[4] + a.elems[8] * b.elems[7], // c21
        a.elems[6] * b.elems[2] + a.elems[7] * b.elems[5] + a.elems[8] * b.elems[8] // c22
    };
    return std::move(m);
}

// this may have to be compiled with a different compiler: NOT HEADER ONLY
// readonly: par_unseq
template <typename Container>
void Matrix2d<Container>::apply3(Vectors<Container>& transform)
{
    auto& e = elems;
    std::transform(std::begin(transform), std::end(transform), std::begin(transform), [&e](PodClass a) {
        PodClass value {
            (e[0] * a.x + e[1] * a.y + e[2] * a.coords[2]),
            (e[3] * a.x + e[4] * a.y + e[5] * a.coords[2]),
            (e[6] * a.x + e[7] * a.y + e[8] * a.coords[2])
        };
        return value;
        /*return PodClass{}.__init({
                (e[0]* a.x +e[1]* a.y +e[2]* a.coords[2]),
                (e[3]* a.x +e[4]* a.y +e[5]* a.coords[2]),
                (e[6]* a.x +e[7]* a.y +e[8]* a.coords[2])}
        );*/
    });
}
template <typename Container>
void Matrix2d<Container>::apply2(Vectors<Container>& transform)
{
    auto& e = elems;
    std::transform(std::begin(transform), std::end(transform), std::begin(transform), [&e](PodClass a) {
        PodClass value {
            (e[0] * a.x + e[1] * a.y + e[2] * 1),
            (e[3] * a.x + e[4] * a.y + e[5] * 1)
        };
        return value;
        /*return PodClass{}.__init({
                (e[0] * a.x + e[1] * a.y + e[2] * 1),
                (e[3] * a.x + e[4] * a.y + e[5] * 1)}
        );*/
    });
}

template <typename Container>
Stack2d<Container>::Stack2d()
    : std::vector<Matrix2d<Container>>() { };
template <>
Stack2d<std::vector<Vector2D<float>>>::Stack2d()
    : std::vector<Matrix2d<std::vector<Vector2D<float>>>>() { };
template <>
Stack2d<std::vector<Vector2D<double>>>::Stack2d()
    : std::vector<Matrix2d<std::vector<Vector2D<double>>>>() { };
// todo span
template <>
Stack2d<std::vector<sp::timecode<float>>>::Stack2d()
    : std::vector<Matrix2d<std::vector<sp::timecode<float>>>>() { };
template <>
Stack2d<std::vector<sp::timecode<double>>>::Stack2d()
    : std::vector<Matrix2d<std::vector<sp::timecode<double>>>>() { };

template <typename Container>
void Stack2d<Container>::identity()
{
    this->clear();
}
template void Stack2d<std::vector<Vector2D<float>>>::identity();
template void Stack2d<std::vector<Vector2D<double>>>::identity();
// todo span
template void Stack2d<std::vector<sp::timecode<float>>>::identity();
template void Stack2d<std::vector<sp::timecode<double>>>::identity();

template <typename Container>
void Stack2d<Container>::scale(T x, T y)
{
    if (!((T(1.0) == x) && (T(1.0) == y)))
        this->push_back(Matrix2d<Container>::scale(x, y));
}
template void Stack2d<std::vector<Vector2D<float>>>::scale(float x, float y);
template void Stack2d<std::vector<Vector2D<double>>>::scale(double x, double y);
// todo span
template void Stack2d<std::vector<sp::timecode<float>>>::scale(float x, float y);
template void Stack2d<std::vector<sp::timecode<double>>>::scale(double x, double y);

template <typename Container>
void Stack2d<Container>::rotate(T deg)
{
    if (!(deg == T(0.0)))
        this->push_back(Matrix2d<Container>::rotate(deg));
}
template void Stack2d<std::vector<Vector2D<float>>>::rotate(float deg);
template void Stack2d<std::vector<Vector2D<double>>>::rotate(double deg);
// todo span
template void Stack2d<std::vector<sp::timecode<double>>>::rotate(double deg);
template void Stack2d<std::vector<sp::timecode<float>>>::rotate(float deg);

template <typename Container>
void Stack2d<Container>::translate(T x, T y)
{
    if (!((T(0.0) == x) && (T(0.0) == y)))
        this->push_back(Matrix2d<Container>::translate(x, y));
}
template void Stack2d<std::vector<Vector2D<float>>>::translate(float x, float y);
template void Stack2d<std::vector<Vector2D<double>>>::translate(double x, double y);
template void Stack2d<std::vector<sp::timecode<float>>>::translate(float x, float y);
template void Stack2d<std::vector<sp::timecode<double>>>::translate(double x, double y);