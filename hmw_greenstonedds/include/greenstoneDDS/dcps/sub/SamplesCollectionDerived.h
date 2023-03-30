#ifndef __GSTONE_SAMPLES_COLLECTION_DERIVED_API_H
#define __GSTONE_SAMPLES_COLLECTION_DERIVED_API_H

#include <memory>

#include "gs_dds_def.h"

#include "SamplesCollectionBase.h"
#include "LoanableTypeData.h"

namespace dds
{
    namespace sub
    {
        template<typename T>
        class GS_DDS4CPP_API SamplesCollectionDerived : public dds::sub::SamplesCollectionBase
        {
        public:
            typedef std::shared_ptr<LoanableTypeData<T>> data_ptr;
        public:
            SamplesCollectionDerived();
            ~SamplesCollectionDerived();
        public:
            inline void allocate_memory(size_t);
            T& get_data_by_index(size_t);
            T& operator[] (size_t);
        private:
            std::vector<data_ptr> loanabletypedata_vec;
        };
    }
}

template<typename T> 
dds::sub::SamplesCollectionDerived<T>::SamplesCollectionDerived()
{
    loanabletypedata_vec.clear();
}

template<typename T> 
dds::sub::SamplesCollectionDerived<T>::~SamplesCollectionDerived()
{
}

template<typename T> 
void dds::sub::SamplesCollectionDerived<T>::allocate_memory(size_t sample_count)
{
    data_amount = sample_count;
    size_t index = 0;
    while (index != sample_count)
    {
        std::shared_ptr<LoanableTypeData<T>> loanabledata_ptr = std::make_shared<LoanableTypeData<T>>();
        loanabletypedata_vec.push_back(loanabledata_ptr);
        dds::sub::LoanableData* data_ptr = (dds::sub::LoanableData*)(loanabletypedata_vec[index].get());
        loanabledata_vec.push_back(data_ptr);
        ++index;
    }
}

template<typename T> 
T &dds::sub::SamplesCollectionDerived<T>::get_data_by_index(size_t index)
{
    if (data_amount > 0 && index >= 0 && index < data_amount)
    {
        return ((loanabletypedata_vec[index])->to_user_type());
    }
}

template<typename T> 
T &dds::sub::SamplesCollectionDerived<T>::operator[](size_t index)
{
    return this->get_data_by_index(index);
}

#endif