#ifndef GS_CDR_UTIL_H
#define GS_CDR_UTIL_H
#include <type_traits>

namespace gstone
{

class cdrutil
{
public:
inline static std::size_t alignment_bytes(std::size_t _cur_al, std::size_t _size)
{
    return ((((_cur_al+_size-1))&(~(_size-1)))+_size);
}

//primitive
template<typename T,
typename std::enable_if<!std::is_class<T>{},bool>::type = true>
static std::size_t alignment(std::size_t _cur_al, const T &_val)
{
    return alignment_bytes(_cur_al, sizeof(T));
}

template<typename T,
typename std::enable_if<std::is_class<T>{},bool>::type = true>
static std::size_t alignment(std::size_t _cur_al, const T &_val)
{
    return _val.max_align_size(_cur_al);
}

template<typename T, std::size_t N>
static std::size_t alignment(std::size_t _cur_al, const std::array<T,N> &_val)
{
    if(N < 1)
    {
        return _cur_al;
    }

    std::size_t one_ele = cdrutil::alignment(1, _val[0]);
    return (_cur_al + one_ele*N);

}

template<typename T>
static std::size_t alignment(std::size_t _cur_al, const std::vector<T> &_val)
{
    if(_val.size() < 1)
    {
        return 0;
    }
    std::size_t cur = _cur_al;
    cur = cdrutil::alignment(cur, 4);
    std::size_t one_ele = cdrutil::alignment(1, _val[0]);
    return (cur + one_ele*_val.size());
}

template<typename K,typename V>
static std::size_t alignment(std::size_t _cur_al, const std::map<K,V> &_val)
{
    if(_val.size() < 1)
    {
        return 0;
    }

    std::size_t cur = _cur_al;
    cur = cdrutil::alignment(cur, 4);
    std::size_t k_ele = cdrutil::alignment(1, K());
    std::size_t v_ele = cdrutil::alignment(1, V());

    return (cur + (k_ele+v_ele)*_val.size());
}

};

}

#endif /* GS_CDR_UTIL_H */
