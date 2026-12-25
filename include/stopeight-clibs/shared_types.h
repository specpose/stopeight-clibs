// Copyright (C) 2017 Fassio Blatter
// GNU Lesser General Public License, version 2.1

#ifndef SHARED_TYPES_H
#define SHARED_TYPES_H

#include <algorithm>

namespace sp {
    struct fixpoint {
	    enum Type {
		    EMPTY = 0,
		    FIXPOINT
	    };
    };
    struct tct {
	    enum Type {
		    EMPTY = 0,
		    SWING,
		    CREST,
		    DUNE,
		    EDGE,
		    LEGALSEGMENT,
		    CLIFF,
		    SPIRAL,
		    //Corner??
		    STRAIGHT
	    };
    };
    struct cover {
	    enum Type {
		    EMPTY = 0,
		    SWELL,
		    SPIRAL,
		    ZIGZAG
	    };
    };
	//ENABLE_IF does work for classes (not in MSVC doc)
	template<class T,
		typename = typename std::enable_if_t<std::is_arithmetic<T>::value
		>
	>struct timecode {//inheritance AND data members present, or tuple: not pod
        typedef typename fixpoint::Type fixpointType;
        typedef typename tct::Type tctType;
        typedef typename cover::Type coverType;
		using value_type = T;
		static const std::size_t Size = 2;
		timecode(const T a = 0, const T b = 0) {
			x = a;
			y = b;
			type = fixpointType::EMPTY;
			tct_type = tctType::EMPTY;
			cov_type = coverType::EMPTY;
		}
		const timecode<T> operator+=(const timecode<T> other) {
			x += other.x;
			y += other.y;
			//type = fixpointType::EMPTY;//Bug?
			//tct_type = tctType::EMPTY;
			//cov_type = coverType::EMPTY;
			return *this;
		}
		bool operator==(const timecode<T>& other) {
			return (x == other.x && y == other.y);
		}
		auto category() {
			return type;
		}
		void set_category(unsigned int type) {
			this->type = type;
		}

		T get_x() { return x; };
		T get_y() { return y; };
		void set_x(T other) { x = other; };
		void set_y(T other) { y = other; };

		T x;//1
		T y;//2
		unsigned int type;//3
		unsigned int tct_type;//4
		unsigned int cov_type;//5
	};
	
	template<typename T> using input_iterator = typename std::enable_if_t < std::is_base_of<std::input_iterator_tag, typename std::iterator_traits<T>::iterator_category>::value>; //&& std::is_arithmetic<typename std::iterator_traits<T>::value_type::value_type>::value>;
	template<typename T> using random_access = typename std::enable_if_t<std::is_base_of<std::random_access_iterator_tag, typename std::iterator_traits<T>::iterator_category>::value>; //&& std::is_arithmetic<typename std::iterator_traits<T>::value_type::value_type>::value>;

	struct sharing_functor_tag {};
	struct propagating_functor_tag : sharing_functor_tag {};
	struct readonly_functor_tag : propagating_functor_tag {};
	template<class R,class... Args> class functor {//: public std::function<R,Args...> {
	public:
		virtual ~functor() {};
		virtual R operator()(Args... arguments) = 0;
	};
	//member variables can be assigned from within operator(), strictly sequential
	template<class R, class... Args> class sharing_functor : public functor<R, Args...> {
	public:
		using functor_category = sharing_functor_tag;
	};
	//member variables can be assigned from within operator(), but this is non-blocking
	//is it still sequential when out of order threads terminate earlier?
	template<class R, class... Args> class propagating_functor : public sharing_functor<R, Args...> {
	public:
		using functor_category = propagating_functor_tag;
	};
	//member variables (should) not be assigned from within operator()
	template<class R, class... Args> class readonly_functor : public propagating_functor<R, Args...> {
	public:
		using functor_category = readonly_functor_tag;
	};
	template<class Ftor> struct functor_traits{
		using functor_category = typename Ftor::functor_category;
	};
}
#endif
