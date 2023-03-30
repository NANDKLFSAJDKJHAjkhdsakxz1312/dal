#ifndef __GSTONE_SAMPLESCOLLECTION_API_H
#define __GSTONE_SAMPLESCOLLECTION_API_H

#include <memory>
#include <vector>
#include "LoanableData.h"
#include "LoanableTypeData.h"

#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
    namespace sub
    {
        template<typename T>
        class GS_DDS4CPP_API SamplesCollection
        {
        public:
            typedef std::shared_ptr<LoanableTypeData<T>> data_ptr;
        public:
            SamplesCollection();
            ~SamplesCollection();
        public:
            void allocate_memory(size_t);
            const UINT32_T get_data_count() const;
            data_ptr get_loanabledata_ptr(size_t);
            T& get_data_by_index(size_t);
            T& operator[] (size_t);
        private:
            std::vector<data_ptr> data_seq;
            size_t data_amount;
        };
    }
}

template <typename T>
dds::sub::SamplesCollection<T>::SamplesCollection()
{
    data_seq.clear();
    data_amount = 0;
}

template <typename T>
dds::sub::SamplesCollection<T>::~SamplesCollection()
{
}

template <typename T>
void dds::sub::SamplesCollection<T>::allocate_memory(size_t sample_count)
{
    data_seq.clear();
    data_amount = sample_count;
    while (sample_count != 0)
    {
        std::shared_ptr<LoanableTypeData<T>> loanabledata_ptr = std::make_shared<LoanableTypeData<T>>();
        data_seq.push_back(loanabledata_ptr);
        sample_count--;
    }
}

template<typename T>
const UINT32_T dds::sub::SamplesCollection<T>::get_data_count() const
{
    return this->data_amount;
}

template<typename T>
std::shared_ptr<dds::sub::LoanableTypeData<T>> dds::sub::SamplesCollection<T>::get_loanabledata_ptr(size_t index)
{
    if (data_amount > 0 && index >= 0 && index < data_amount)
        return data_seq[index];
    else
        return nullptr;
}

template<typename T>
T& dds::sub::SamplesCollection<T>::get_data_by_index(size_t index)
{
    if (data_amount > 0 && index >= 0 && index < data_amount)
    {
        return ((data_seq[index])->to_user_type());
    }
    std::cerr << "Error when getting sample.\n";
}

template<typename T>
T& dds::sub::SamplesCollection<T>::operator[](size_t index)
{
    return get_data_by_index(index);
}

__GS_DDS4CPP_END_DECLS

#endif