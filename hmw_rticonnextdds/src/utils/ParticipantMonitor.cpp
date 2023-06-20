#include "hmw_rticonnextdds/utils/ParticipantMonitor.hpp"

void ParticipantBuiltinTopicDataListener::on_data_available(
	DDSDataReader *reader) {
    std::cout << "ParticipantBuiltinTopicDataListener::on_data_available()" << std::endl; 
    
    DDSParticipantBuiltinTopicDataDataReader 
    *builtinTopicDataReader = (DDSParticipantBuiltinTopicDataDataReader*) reader;

    DDS_ParticipantBuiltinTopicData received_data;
    DDS_SampleInfo sample_info;

    if (builtinTopicDataReader->take_next_sample(
        received_data, sample_info)!= DDS_RETCODE_OK) {
        std::cout << "builtinTopicDataReader read error." << std::endl;
    }

    if (sample_info.valid_data) {
        DDSDomainParticipant * localParticipant = 
        builtinTopicDataReader->get_subscriber()->get_participant();
        DDS_ReturnCode_t retCode;
        // check user_data for access control
        
        printf("### key:");
        for (int i = 0; i < 4; i++) {
            printf("%0x", *(received_data.key.value + i));
        }
        printf("\n");
        std::cout << "vendor_builtin_endpoints: " << received_data.vendor_builtin_endpoints << std::endl;

        std::cout << "received_data.user_data.value: " << received_data.user_data.value._length << std::endl;

        DDS_InstanceHandleSeq p_handle_seq;
        localParticipant->get_discovered_participants(p_handle_seq);
        std::cout << "p_handle_seq._length: " <<  p_handle_seq._length << std::endl;
        DDS_InstanceHandle_t p_handle;
        p_handle_seq.to_array(&p_handle, 1);
        printf("### p_handle:");
        for (int i = 0; i < 16; i++) {
            printf("%0x", *(p_handle.keyHash.value + i));
        }
        printf("\n");
        // DDS_Octet *received_value = received_data.user_data.value.get_contiguous_buffer();
        // if (*received_value != 0x9) {
        //     retCode = localParticipant->ignore_participant(sample_info.instance_handle);
        // }
        // else {
        //     retCode = localParticipant->resume_endpoint_discovery(sample_info.instance_handle);
        // }
    }

    // if (builtinTopicDataReader->return_loan(received_data, sample_info) != DDS_RETCODE_OK) {
    // }
}
