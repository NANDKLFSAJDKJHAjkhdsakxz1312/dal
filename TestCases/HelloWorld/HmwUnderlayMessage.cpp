#include "HmwUnderlayMessage.hpp"

#define DATA_IMPL_PTR dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)

std::atomic<bool> HmwUnderlayMessage::loaded_flag_ = {false};
create_func* HmwUnderlayMessage::create_func_ = nullptr;
destroy_func* HmwUnderlayMessage::destroy_func_ = nullptr;
void* HmwUnderlayMessage::lib_handle_ = nullptr;

HmwUnderlayMessage::HmwUnderlayMessage()
{
    if (!loaded_flag_.load()) {
        std::cerr << "[HmwUnderlayMessage]: "
                  << "HmwUnderlayMessage lib has not been loaded." << std::endl;
        return;
    }
    data_impl_ = create_func_();
}

void HmwUnderlayMessage::timestamp(int32_t _timestamp)
{
    DATA_IMPL_PTR->timestamp(_timestamp);
}
int32_t& HmwUnderlayMessage::timestamp() const
{
    return DATA_IMPL_PTR->timestamp();
}

void HmwUnderlayMessage::seq(int32_t _seq)
{
    DATA_IMPL_PTR->seq(_seq);
}
int32_t& HmwUnderlayMessage::seq() const
{
    return DATA_IMPL_PTR->seq();
}

uint32_t HmwUnderlayMessage::get_data_length() const
{
    return DATA_IMPL_PTR->get_data_length();
}

void HmwUnderlayMessage::set_data_length(uint32_t len)
{
    DATA_IMPL_PTR->set_data_length(len);
}

uint8_t* HmwUnderlayMessage::get_data_ptr() const
{
    return DATA_IMPL_PTR->get_data_ptr();
}

uint32_t HmwUnderlayMessage::get_datatype_length() const
{
    return DATA_IMPL_PTR->get_datatype_length();
}

void HmwUnderlayMessage::set_datatype_length(uint32_t len)
{
    DATA_IMPL_PTR->set_datatype_length(len);
}

uint8_t* HmwUnderlayMessage::get_datatype_ptr() const
{
    return DATA_IMPL_PTR->get_datatype_ptr();
}

void HmwUnderlayMessage::seq_num(uint64_t _seq_num)
{
    DATA_IMPL_PTR->seq_num(_seq_num);
}
uint64_t& HmwUnderlayMessage::seq_num() const
{
    return DATA_IMPL_PTR->seq_num();
}

uint32_t HmwUnderlayMessage::get_sender_id_length() const
{
    return DATA_IMPL_PTR->get_sender_id_length();
}

void HmwUnderlayMessage::set_sender_id_length(uint32_t len)
{
    DATA_IMPL_PTR->set_sender_id_length(len);
}

uint8_t* HmwUnderlayMessage::get_sender_id_ptr() const
{
    return DATA_IMPL_PTR->get_sender_id_ptr();
}

uint32_t HmwUnderlayMessage::get_spare_id_length() const
{
    return DATA_IMPL_PTR->get_spare_id_length();
}

void HmwUnderlayMessage::set_spare_id_length(uint32_t len)
{
    DATA_IMPL_PTR->set_spare_id_length(len);
}

uint8_t* HmwUnderlayMessage::get_spare_id_ptr() const
{
    return DATA_IMPL_PTR->get_spare_id_ptr();
}

HmwUnderlayMessage::~HmwUnderlayMessage()
{
    if (!loaded_flag_.load()) {
        std::cerr << "[HmwUnderlayMessage]: "
                  << "HmwUnderlayMessage lib has not been loaded." << std::endl;
        return;
    }
    destroy_func_(DATA_IMPL_PTR);
}

void HmwUnderlayMessage::Enable()
{
    if (loaded_flag_.load()) {
        return;
    }

    const char* root_dir = getenv("UNDERLAYMESSAGE_IMPL_PATH");
    std::string path;
    if (root_dir == nullptr || std::string(root_dir).empty()) {
        path = "./libhmw_message_underlaymessage_fastdds.so";
    } else {
        path = root_dir;
    }

    if (access(path.c_str(), F_OK) == -1) {
        path = "/usr/lib/libhmw_message_underlaymessage_fastdds.so";
    }

    if (access(path.c_str(), F_OK) == -1) {
        std::cerr << "UNDERLAYMESSAGE_IMPL_PATH is invalid. cannot find msg's lib." << std::endl;
        exit(1);
    }

    lib_handle_ = dlopen(path.c_str(), RTLD_NOW);
    if (lib_handle_ == nullptr) {
        std::cerr << "ERROR: Unable to open plugin:" << dlerror() << std::endl;
        exit(1);
    }
    create_func_ = (create_func*)dlsym(lib_handle_, "create_msg");
    const char* create_err = dlerror();
    if (create_err) {
        std::cerr << "Cannot load symbol create_msg: " << create_err << '\n';
        exit(1);
    }

    destroy_func_ = (destroy_func*)dlsym(lib_handle_, "destroy_msg");
    const char* destroy_err = dlerror();
    if (destroy_err) {
        std::cerr << "Cannot load symbol destroy_msg: " << destroy_err << '\n';
        exit(1);
    }

    loaded_flag_.store(true);
}

void HmwUnderlayMessage::Disable()
{
    if (!loaded_flag_.load()) {
        std::cerr << "[HmwUnderlayMessage::Disable]: "
                  << "HmwUnderlayMessage lib has not been loaded." << std::endl;
        return;
    }
    dlclose(lib_handle_);
    loaded_flag_.store(false);
}

void* HmwUnderlayMessage::GetTypeSupport()
{
    if (!loaded_flag_.load()) {
        std::cerr << "[HmwUnderlayMessage::GetTypeSupport]: "
                  << "HmwUnderlayMessage lib has not been loaded." << std::endl;
        return nullptr;
    }
    get_type_support* func = (get_type_support*)dlsym(lib_handle_, "HmwUnderlayMessageTypeSupport");
    return func();
}
