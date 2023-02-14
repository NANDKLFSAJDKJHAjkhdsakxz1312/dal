#include "hmw/sequence_base.h"


int main(void){
    SEQUENCE(uint16_t) seq_int = {};
    INIT_SEQUENCE(uint16_t, &seq_int)

    PUSH_BACK_SEQUENCE(uint16_t, &seq_int, 10);
    GET_ELEMENT_SEQUENCE(uint16_t, &seq_int, 0);

    return 0;
}