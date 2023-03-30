#ifndef __GSTONE_LOANABLEDATA_API_H
#define __GSTONE_LOANABLEDATA_API_H

#include "DataReader.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
	namespace sub
	{
		class GS_DDS4CPP_API LoanableData
		{
			friend class dds::sub::DataReader;
		public:
			LoanableData(const LoanableData &data) = delete;
			LoanableData(LoanableData &&data) = delete;
			LoanableData& operator=(const LoanableData &data) = delete;
			LoanableData& operator=(LoanableData &&data) = delete;
		
		protected:
			LoanableData() = default;
			~LoanableData()
			{
				ptr = nullptr;
			}
			void* get_loanable_ptr() const
			{
				return ptr;
			}
			void set_loanable_ptr(void *ptr)
			{
				this->ptr = ptr;
			}

			virtual void* get_user_data_ptr()
			{
				return nullptr;
			}

		private:
			void *ptr = nullptr;
		};
	}
}

__GS_DDS4CPP_END_DECLS


#endif