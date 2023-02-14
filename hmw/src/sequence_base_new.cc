#include "hmw/sequence_base.h"
#ifdef __cplusplus
extern "C"
{
#endif

struct SEQUENCE_BASE * new_sequence_base(
    const char* type_name, uint64_t type_size, uint64_t capacity){
    struct SEQUENCE_BASE * sequence = (struct SEQUENCE_BASE *)malloc(sizeof(struct SEQUENCE_BASE));

    sequence->_size = 0;
    sequence->_capacity = capacity;
    
    sequence->_type_name = type_name;
    sequence->_element_size = type_size;

    sequence->_handle = (uint8_t*) malloc(capacity*type_size);
    memset(sequence->_handle, 0, capacity*type_size);
    return sequence;
}

#ifdef __cplusplus
}
#endif
