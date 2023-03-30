#ifndef __TYPE_OBJECT_HASH_ID_H__
#define __TYPE_OBJECT_HASH_ID_H__

#include "TypeDefs.h"

#include <cstring>

namespace dds{
namespace xtypes {

// First 14 bytes of MD5 of the serialized TypeObject using XCDR
// version 2 with Little Endian encoding
typedef octet EquivalenceHash[14];

class TypeObjectHashId
{
public:
    TypeObjectHashId();

    ~TypeObjectHashId();

    TypeObjectHashId(const TypeObjectHashId& x) = default;

    TypeObjectHashId(TypeObjectHashId&& x) = default;

    TypeObjectHashId& operator=(const TypeObjectHashId& x) = default;
 
    TypeObjectHashId& operator=(TypeObjectHashId&& x) = default;

    inline void set_d(uint8_t d) {
        d_ = d;
    }

    inline uint8_t get_d() const {
        return d_;
    }

    inline void set_hash(EquivalenceHash& _hash) {
        memcpy(hash_, _hash, sizeof(hash_));
        d_ = EK_COMPLETE;
    }

    inline const EquivalenceHash& get_hash() const {
        return hash_;
    }


public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    uint8_t d_;

    EquivalenceHash hash_;

};

}
}


#endif

