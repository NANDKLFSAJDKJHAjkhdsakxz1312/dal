#ifndef __GSTONE_SAMPLES_COLLECTION_BASE_API_H
#define __GSTONE_SAMPLES_COLLECTION_BASE_API_H

#include <vector>

#include "gs_dds_def.h"
#include "LoanableData.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
    namespace sub
    {
        class GS_DDS4CPP_API SamplesCollectionBase
        {
        public:
            SamplesCollectionBase() { loanabledata_vec.clear(); }
            ~SamplesCollectionBase() = default;
        public:
            inline virtual const UINT32_T get_data_count() const;
            inline virtual std::vector<LoanableData*>& get_data_vec();
            inline virtual void allocate_memory(size_t);
        public:
            std::vector<dds::sub::LoanableData*> loanabledata_vec;
            size_t data_amount = 0;
        };
    }
}

const UINT32_T dds::sub::SamplesCollectionBase::get_data_count() const
{
    return this->data_amount;
}

std::vector<dds::sub::LoanableData*>& dds::sub::SamplesCollectionBase::get_data_vec()
{
    return loanabledata_vec;
}

void dds::sub::SamplesCollectionBase::allocate_memory(size_t sample_count)
{
    ;
}

__GS_DDS4CPP_END_DECLS

#endif

