#ifndef __DYNAMIC_DATA_FACTORY_H__
#define __DYNAMIC_DATA_FACTORY_H__

#include <memory>

#include "TypeDefs.h"

namespace dds {
namespace xtypes {

class DynamicTypeBuilder;
class DynamicData; 
class DynamicType;
typedef std::shared_ptr<DynamicType> DynamicType_ptr;

class GS_DDS4CPP_API DynamicDataFactory
{
protected:
    DynamicDataFactory();

    ReturnCode_t create_members(
        DynamicData* pData,
        DynamicType_ptr pType);

public:
    ~DynamicDataFactory();

    static DynamicDataFactory* get_instance();

    static ReturnCode_t delete_instance();

    //DynamicData* create_data(DynamicTypeBuilder* pBuilder);
    //std::shared_ptr<DynamicData> create_data(DynamicType_ptr pType); 

    DynamicData* create_data(DynamicType_ptr pType); 
    ReturnCode_t delete_data(DynamicData* pData);
    DynamicData* create_copy(const DynamicData* data);
};

}
}

#endif

