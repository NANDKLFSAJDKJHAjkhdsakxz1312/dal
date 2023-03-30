#ifndef __GSTONE_LOANABLETYPEDATA_API_H
#define __GSTONE_LOANABLETYPEDATA_API_H

#include "LoanableData.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
	namespace sub
	{
		template<typename T>
		class GS_DDS4CPP_API LoanableTypeData : public LoanableData
		{
		public:
			LoanableTypeData() = default;
			LoanableTypeData(const LoanableTypeData &data) = delete;
			LoanableTypeData(LoanableTypeData &&data) = delete;
			LoanableTypeData& operator=(const LoanableTypeData &data) = delete;
			LoanableTypeData& operator=(LoanableTypeData &&data) = delete;
			~LoanableTypeData()
			{
				if (m_user_data != nullptr)
				{
					delete m_user_data;
					m_user_data = nullptr;
				}
			}

			T& to_user_type()
			{
				return *static_cast<T*>(get_loanable_ptr());
			}
			const T& to_user_type() const
			{
				return *static_cast<const T*>(get_loanable_ptr());
			}

		protected:
			void* get_user_data_ptr() override
			{
				if (m_user_data == nullptr)
				{
					m_user_data = new T;
				}
				set_loanable_ptr(reinterpret_cast<void*>(m_user_data));
				return get_loanable_ptr();
			}

		private:
			T *m_user_data = nullptr;
		};

	}
}

__GS_DDS4CPP_END_DECLS

#endif