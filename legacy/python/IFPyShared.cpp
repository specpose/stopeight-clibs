#include <IFPyShared.h>

template <typename F>
ListCopyableWrapper<F>::ListCopyableWrapper(const F& other)
    : F(other) { };
template ListCopyableWrapper<ListCopyable<dpoint>>::ListCopyableWrapper(const ListCopyable<dpoint>& other);
template ListCopyableWrapper<TurnAnalyzer<dpoint>>::ListCopyableWrapper(const TurnAnalyzer<dpoint>& other); // call to member

template <typename F>
ListCopyableWrapper<F>::ListCopyableWrapper(py::array_t<sp::timecode<double>, py::array::c_style> other)
    : F()
{
    auto r = other.unchecked<1>();
    for (py::ssize_t i = 0; i < r.shape(0); i++) {
        auto point = dpoint(qreal(r.data(i)->x), qreal(r.data(i)->y));
        point.position = i;
        this->push_back(point);
    }
}
template ListCopyableWrapper<ListCopyable<dpoint>>::ListCopyableWrapper(py::array_t<sp::timecode<double>, py::array::c_style> other);
template ListCopyableWrapper<TurnAnalyzer<dpoint>>::ListCopyableWrapper(py::array_t<sp::timecode<double>, py::array::c_style> other);

template <typename F>
py::array_t<sp::timecode<double>, py::array::c_style> ListCopyableWrapper<F>::toPyArray()
{
    auto arr = py::array_t<sp::timecode<double>, py::array::c_style>(this->size());
    auto r = arr.mutable_unchecked<1>();
    for (py::ssize_t i = 0; i < r.shape(0); i++) {
        const sp::timecode<double> tc { this->at(i).x(), this->at(i).y() };
        r(i) = tc;
    }
    return arr;
}
template py::array_t<sp::timecode<double>, py::array::c_style> ListCopyableWrapper<TurnAnalyzer<dpoint>>::toPyArray();
template py::array_t<sp::timecode<double>, py::array::c_style> ListCopyableWrapper<ListCopyable<dpoint>>::toPyArray();

ListSwitchableWrapper::ListSwitchableWrapper(ListSwitchable<dpoint>&& other)
    : ListSwitchable<dpoint> { std::move(other) } { };

ListSwitchableWrapper::ListSwitchableWrapper(py::array_t<sp::timecode<double>, py::array::c_style> other)
    : ListSwitchable<dpoint>()
{
    auto r = other.unchecked<1>();
    for (py::ssize_t i = 0; i < r.shape(0); i++) {
        auto point = dpoint(qreal(r.data(i)->x), qreal(r.data(i)->y));
        point.position = i;
        this->push_back(point);
    }
}

py::array_t<sp::timecode<double>, py::array::c_style> ListSwitchableWrapper::toPyArray()
{
    auto arr = py::array_t<sp::timecode<double>, py::array::c_style>(this->size());
    auto r = arr.mutable_unchecked<1>();
    for (py::ssize_t i = 0; i < r.shape(0); i++) {
        const sp::timecode<double> tc { this->at(i).x(), this->at(i).y() };
        r(i) = tc;
    }
    return arr;
}
