#include <array>
#include <iostream>
#include <iterator>
// #include <stdio.h>
#include <vector>

namespace stopeight {
namespace matrix {

    /*template<typename T,
            typename tf= typename std::enable_if_t<std::is_arithmetic<T>::value>
            > class Vector2D {
    public:
            using value_type = T;
            static const std::size_t Size = 2;

            Vector2D(const T a = 0, const T b = 0);

            T x = 0;
            T y = 0;
    };*/

    // POD
    template <typename T>
    struct Vector2d {
        T x, y;
    };

#ifdef WITH_GOOPAX
#include <goopax>
#endif

    /* Col Major 2D*/
    template <typename T>
    struct Matrix2d {
        // public:
        static Matrix2d identity();

        T det();

        bool isSingular();

        static Matrix2d scale(const T& x, const T& y);

        static Matrix2d rotate(double deg);

        static Matrix2d translate(const T& x, const T& y);
        double static _radToDeg(double rad);
        double static _degToRad(double deg);

        // private:
        // static bool operator==(const Matrix2d& a, const Matrix2d& b);
        static Matrix2d mul(const Matrix2d& a, const Matrix2d& b);
        T x1, x2, x3, y1, y2, y3, z1, z2, z3;
    };

    template <typename T>
    class Stack2d : public std::vector<Matrix2d<T>> {

    public:
        using std::vector<Matrix2d<T>>::vector;

        void identity();
        void scale(const T& x, const T& y);
        void rotate(double deg);
        void translate(const T& x, const T& y);
    };

    template <typename pod_T>
    class Vectors {
    public:
        Vectors(pod_T* ptr, std::size_t size)
            : _size(size)
            , storage(ptr)
        {
        }
        virtual ~Vectors()
        {
        }

        template <typename T>
        void apply(const Stack2d<T>& stack);
        template <typename T>
        void apply(const Matrix2d<T>& matrix);

        pod_T& operator[](std::size_t i)
        {
            return storage[i];
        }
        std::size_t size()
        {
            return _size;
        }

    protected:
        pod_T* storage;

    private:
        std::size_t _size;
    };

}
}