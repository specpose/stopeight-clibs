#include "stopeight-clibs-matrix/Matrix2.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

// not available on windows:
#ifndef M_PI
#define M_PI 3.14159265358979323846264338327950288
#endif

namespace stopeight {
namespace matrix {

    /*template<typename T, typename tf> Vector2D<T, tf>::Vector2D(const T a, const T b) {
            x = a;
            y = b;
    }
    template Vector2D<double>::Vector2D(const double, const double);
    template Vector2D<float>::Vector2D(const float, const float);*/

#ifdef WITH_GOOPAX
    GOOPAX_PREPARE_STRUCT(Vector2d)
    namespace goopax
//{
//    template<typename T>
//    struct goopax_struct_type<Vector2d<T>>
//    {
//        using type = T;
//    };
//    template<typename T, typename X>
//    struct goopax_struct_changetype<Vector2d<T>, X>
//    {
//        using type = Vector2d< typename goopax_struct_changetype<T, X>::type >;
//    };
//}
#endif
        template <typename T>
        Vector2d<T> operator+(const Vector2d<T>& a, const Vector2d<T>& b)
    {
        auto c = Vector2d<T> {};
        c.x = a.x + b.x;
        c.y = a.y + b.y;
        return c;
    };
    template <typename T>
    std::ostream& operator<<(std::ostream& os, const Vector2d<T>& v)
    {
        os << "(";
        os << v.x << ",";
        os << v.y;
        os << ")" << std::endl;
        return os;
    }

#ifdef __CUDACC__
    template <typename pod_T>
    class CuVectors : public Vectors<pod_T> {
    public:
        using Vectors<pod_T>::Vectors;
        template <typename T>
        void apply(const Stack2d<T>& stack);
        template <typename T>
        void apply(const Matrix2d<T>& matrix);
    };
#endif
#ifdef WITH_GOOPAX
    template <typename pod_T>
    class GooVectors : public Vectors<pod_T> {
    public:
        GooVectors(pod_T* ptr, std::size_t size)
            : Vectors<pod_T>(ptr, size)
            , dev(goopax::default_device(goopax::env_CUDA))
            , storage_(dev, size, storage)
        {
        }
        template <typename T>
        void apply(const Stack2d<T>& stack);
        template <typename T>
        void apply(const Matrix2d<T>& matrix);

    protected:
        goopax::goopax_device dev;
        goopax::buffer<pod_T> storage_;
    };
#endif

    template <typename pod_T>
    template <typename T>
    void Vectors<pod_T>::apply(const Stack2d<T>& stack)
    {
        auto first = std::begin(stack);
        if (first != std::end(stack)) {
#if DEBUG
            if (*first == Matrix2d<T>::identity())
                throw std::logic_error("multiplying identity matrix has performance penalty.");
            if (first->isSingular())
                throw std::logic_error("singular matrices are not invertible.");
#endif
            Matrix2d<T> all = *first;
            std::for_each(++first, std::end(stack), [&all](const Matrix2d<T>& m) {
#if DEBUG
                if (m == Matrix2d<T>::identity())
                    throw std::logic_error("multiplying identity matrix has performance penalty.");
                if (m.isSingular())
                    throw std::logic_error("singular matrices are not invertible.");
#else
                all = Matrix2d<T>::mul(all, m);
#endif
            });
            apply(all);
        }
    }
    template void Vectors<Vector2d<float>>::apply(const Stack2d<float>&);

#ifdef __CUDACC__
    template <typename pod_T>
    template <typename T>
    void CuVectors<pod_T>::apply(const Stack2d<T>& stack)
    {
        auto first = std::begin(stack);
        if (first != std::end(stack)) {
            Matrix2d<T> all = *first;
            std::for_each(++first, std::end(stack), [&all](const Matrix2d<T>& m) { all = Matrix2d<T>::mul(all, m); });
            apply(all);
        }
    }
#endif
#ifdef WITH_GOOPAX
    template <typename pod_T>
    template <typename T>
    void GooVectors<pod_T>::apply(const Stack2d<T>& stack)
    {
        auto first = std::begin(stack);
        if (first != std::end(stack)) {
            Matrix2d<T> all = *first;
            std::for_each(++first, std::end(stack), [&all](const Matrix2d<T>& m) { all = Matrix2d<T>::mul(all, m); });
            apply(all);
        }
    }
#endif

    template <typename pod_T>
    template <typename T>
    void Vectors<pod_T>::apply(const Matrix2d<T>& m)
    {
        std::transform(&this->storage[0], &this->storage[0] + this->size(), &this->storage[0], [&m](pod_T& a) {
            pod_T value { (m.x1 * a.x + m.x2 * a.y + m.x3 * 1), (m.y1 * a.x + m.y2 * a.y + m.y3 * 1) };
            return value;
        });
    }
#ifdef __CUDACC__
    template <typename T, typename pod_T>
    __global__ void cuMatVec(Matrix2d<T>* mu, pod_T* v)
    {
        int i = threadIdx.x;
        // printf("v[%d] is (%f,%f) with
        // %f,%f,%f,%f,%f,%f,%f,%f,%f\n",i,v[i].x,v[i].y,m->x1,m->x2,m->x3,m->y1,m->y2,m->y3,m->z1,m->z2,m->z3);
        pod_T a = v[i];
        Matrix2d<T> m = mu[0];
        pod_T value { (m.x1 * a.x + m.x2 * a.y + m.x3 * 1), (m.y1 * a.x + m.y2 * a.y + m.y3 * 1) };
        v[i] = value;
    }
    template <typename pod_T>
    template <typename T>
    void CuVectors<pod_T>::apply(const Matrix2d<T>& matrix)
    {
        Matrix2d<T>* matrix_;
        // printf("Sizeof Matrix2d is %d",sizeof(matrix));
        pod_T* vectors_;
        // printf("Sizeof this is %d", this->size() * sizeof(pod_T));
        cudaMalloc(&matrix_, sizeof(matrix));
        cudaMalloc(&vectors_, this->size() * sizeof(pod_T));
        cudaMemcpy(matrix_, &matrix, sizeof(matrix), cudaMemcpyHostToDevice);
        cudaMemcpy(vectors_, this->storage, this->size() * sizeof(pod_T), cudaMemcpyHostToDevice);
        cuMatVec<<<1, this->size()>>>(matrix_, vectors_);
        cudaMemcpy(this->storage, vectors_, this->size() * sizeof(pod_T), cudaMemcpyDeviceToHost);
        cudaFree(vectors_);
        cudaFree(matrix_);
    }
#endif
#ifdef WITH_GOOPAX
    template <typename T, typename pod_T>
    void gooMatVec(const Matrix2d<T>& m, pod_T& a)
    {
        typename std::remove_reference<decltype(a)>::type value {};
        // auto value = goopax::make_gpu<pod_T>{};
        // typename goopax::goopax_struct_changetype< pod_T, typename goopax::goopax_struct_type<pod_T>::type >::type
        // value{};
        value.x = (m.x1 * a.x + m.x2 * a.y + m.x3 * 1);
        value.y = (m.y1 * a.x + m.y2 * a.y + m.y3 * 1);
        a = value;
    }
    template <typename pod_T>
    template <typename T>
    void GooVectors<pod_T>::apply(const Matrix2d<T>& m)
    {
        auto k = goopax::kernel(dev, [&](goopax::resource<pod_T>& v) {
            goopax::gpu_for_global(0, this->size(), [&m, &v](goopax::gpu_uint i) { gooMatVec(m, v[i]); });
        });
        k(storage_);
    }
#endif

    template <typename T>
    Matrix2d<T> Matrix2d<T>::identity()
    {
        auto m = Matrix2d<T> { 1, 0, 0, 0, 1, 0, 0, 0, 1 };
        return m;
    }

    template <typename T>
    T Matrix2d<T>::det()
    {
        auto det = x1 * y2 * z3 + y1 * z2 * x3 + z1 * x2 * y3 - x1 * z2 * x3 - y1 * x2 * z3 - z1 * y2 * x3;
        return det;
    }

    template <typename T>
    bool Matrix2d<T>::isSingular()
    {
#if DEBUG
        return (det() == 0);
#else
        return false;
#endif
    }

    template <typename T>
    Matrix2d<T> Matrix2d<T>::scale(const T& x, const T& y)
    {
        auto m = Matrix2d<T> { x, 0, 0, 0, y, 0, 0, 0, 1 };
        return m;
    }

    template <typename T>
    Matrix2d<T> Matrix2d<T>::rotate(double deg)
    {
        T rad = _degToRad(deg);
        auto m = Matrix2d<T> { cos(rad), sin(rad), 0, -sin(rad), cos(rad), 0, 0, 0, 1 };
        return m;
    }

    template <typename T>
    Matrix2d<T> Matrix2d<T>::translate(const T& x, const T& y)
    {
        auto m = Matrix2d<T> { 1, 0, 0, 0, 1, 0, x, y, 1 };
        return m;
    }

    template <typename T>
    double Matrix2d<T>::_radToDeg(double rad)
    {
        return rad / (M_PI / 180);
    }
    template double Matrix2d<float>::_radToDeg(double);

    template <typename T>
    double Matrix2d<T>::_degToRad(double deg)
    {
        return deg * (M_PI / 180);
    }

    template <typename T>
    bool operator==(const Matrix2d<T>& a, const Matrix2d<T>& b)
    {
        return a.x1 == b.x1 && a.x2 == b.x2 && a.x3 == b.x3 && a.y1 == b.y1 && a.y2 == b.y2 && a.y3 == b.y3 && a.z1 == b.z1
            && a.z2 == b.z2 && a.z3 == b.z3;
    }

    template <typename T>
    Matrix2d<T> Matrix2d<T>::mul(const Matrix2d<T>& a, const Matrix2d<T>& b)
    {
        auto m = Matrix2d<T> {
            a.x1 * b.x1 + a.y1 * b.x2 + a.z1 * b.x3, // c00
            a.x1 * b.y1 + a.y1 * b.y2 + a.z1 * b.y3, // c01
            a.x1 * b.z1 + a.y1 * b.z2 + a.z1 * b.z3, // c02
            a.x2 * b.x1 + a.y2 * b.x2 + a.z2 * b.x3, // c10
            a.x2 * b.y1 + a.y2 * b.y2 + a.z2 * b.y3, // c11
            a.x2 * b.z1 + a.y2 * b.z2 + a.z2 * b.z3, // c12
            a.x3 * b.x1 + a.y3 * b.x2 + a.z3 * b.x3, // c20
            a.x3 * b.y1 + a.y3 * b.y2 + a.z3 * b.y3, // c21
            a.x3 * b.z1 + a.y3 * b.z2 + a.z3 * b.z3 // c22
        };
        return m;
    }

    template <typename T>
    void Stack2d<T>::identity()
    {
        this->clear();
    }
    template void Stack2d<float>::identity();
    template void Stack2d<double>::identity();

    template <typename T>
    void Stack2d<T>::scale(const T& x, const T& y)
    {
        if (!((1 == x) && (1 == y)))
            this->push_back(Matrix2d<T>::scale(x, y));
    }
    template void Stack2d<float>::scale(const float&, const float&);
    template void Stack2d<double>::scale(const double&, const double&);

    template <typename T>
    void Stack2d<T>::rotate(double deg)
    {
        if (!(deg == 0))
            this->push_back(Matrix2d<T>::rotate(deg));
    }
    template void Stack2d<float>::rotate(double);
    template void Stack2d<double>::rotate(double);

    template <typename T>
    void Stack2d<T>::translate(const T& x, const T& y)
    {
        if (!((0 == x) && (0 == y)))
            this->push_back(Matrix2d<T>::translate(x, y));
    }
    template void Stack2d<float>::translate(const float&, const float&);
    template void Stack2d<double>::translate(const double&, const double&);

}
}
