#ifndef __GSTONE_SAMPLESCOLLECTION_M_API_H
#define __GSTONE_SAMPLESCOLLECTION_M_API_H

#include <memory>

#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
    namespace sub
    {
        template<typename T>
        class GS_DDS4CPP_API SamplesGroup
        {
        public:
            typedef std::shared_ptr<T> data_ptr;
        public:
            SamplesGroup();
            SamplesGroup(size_t);
            ~SamplesGroup();
        public:
            void allocate_memory(size_t);
        public:
            void* get_data_ptr();
            const UINT32_T get_data_size() const;
            const UINT32_T get_data_count() const;
            T* get_data_by_index(size_t) const;
            T* operator[] (size_t) const;
        private:
            data_ptr data_seq_ptr;
            size_t data_amount;
        };
    }
}

template <typename T>
dds::sub::SamplesGroup<T>::SamplesGroup()
{
    data_seq_ptr = nullptr;
    data_amount = 0;
}

template <typename T>
dds::sub::SamplesGroup<T>::SamplesGroup(size_t sample_count)
{
    this->allocate_memory(sample_count);
}

template <typename T>
dds::sub::SamplesGroup<T>::~SamplesGroup()
{}

template <typename T>
void dds::sub::SamplesGroup<T>::allocate_memory(size_t sample_count)
{
    if (sample_count > 0)
    {
        data_seq_ptr = std::shared_ptr<T>(new T[sample_count], std::default_delete<T[]>());
        data_amount = sample_count;
    }
    else if (sample_count == 0)
    {
        data_seq_ptr = nullptr;
        data_amount = 0;
    }
}

template <typename T>
void* dds::sub::SamplesGroup<T>::get_data_ptr()
{
    return this->data_seq_ptr.get();
}

template <typename T>
const UINT32_T dds::sub::SamplesGroup<T>::get_data_size() const
{
    return sizeof(T);
}

template <typename T>
const UINT32_T dds::sub::SamplesGroup<T>::get_data_count() const
{
    return this->data_amount;
}

template <typename T>
T* dds::sub::SamplesGroup<T>::get_data_by_index(size_t index) const
{
    if (data_amount > 0 && index >= 0 && index < data_amount)
    {
        return ((T*)(data_seq_ptr.get()) + index);
    }
    else
    {
        return nullptr;
    }
}

template <typename T>
T* dds::sub::SamplesGroup<T>::operator[](size_t index) const
{
    return get_data_by_index(index);
}

__GS_DDS4CPP_END_DECLS

#endif