<<<<<<< HEAD

#include "HmwUnderlayMessage.hpp"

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
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->timestamp(_timestamp);
}
int32_t& HmwUnderlayMessage::timestamp() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->timestamp();
}

void HmwUnderlayMessage::seq(int32_t _seq)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->seq(_seq);
}
int32_t& HmwUnderlayMessage::seq()
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->seq();
}

void HmwUnderlayMessage::data(const std::vector<uint8_t>& _data)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->data(_data);
}
void HmwUnderlayMessage::data(std::vector<uint8_t>&& _data)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->data(_data);
}
const std::vector<uint8_t>& HmwUnderlayMessage:: data() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->data();
}

void HmwUnderlayMessage::datatype(const std::vector<uint8_t>& _datatype)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->datatype(_datatype);
}
void HmwUnderlayMessage::datatype(std::vector<uint8_t>&& _datatype)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->datatype(_datatype);
}
const std::vector<uint8_t>& HmwUnderlayMessage::datatype() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->datatype();
}

void HmwUnderlayMessage::seq_num(uint64_t _seq_num)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->seq_num(_seq_num);
}
uint64_t& HmwUnderlayMessage::seq_num()
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->seq_num();
}

void HmwUnderlayMessage::sender_id(const std::vector<uint8_t>& _sender_id)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->sender_id(_sender_id);
}
void HmwUnderlayMessage::sender_id(std::vector<uint8_t>&& _sender_id)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->sender_id(_sender_id);
}
const std::vector<uint8_t>& HmwUnderlayMessage::sender_id() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->sender_id();
}

void HmwUnderlayMessage::spare_id(const std::vector<uint8_t>& _spare_id)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->spare_id(_spare_id);
}
void HmwUnderlayMessage::spare_id(std::vector<uint8_t>&& _spare_id)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->spare_id(_spare_id);
}
const std::vector<uint8_t>& HmwUnderlayMessage::spare_id() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->spare_id();
}

HmwUnderlayMessage::~HmwUnderlayMessage()
{
    if (!loaded_flag_.load()) {
        std::cerr << "[HmwUnderlayMessage]: "
                  << "HmwUnderlayMessage lib has not been loaded." << std::endl;
        return;
    }
    destroy_func_(dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_));
}

void HmwUnderlayMessage::Enable()
{
    if (loaded_flag_.load()) {
        return;
    }

    const char* root_dir = getenv("IMPL_PATH");
    std::string path;
    if (root_dir == nullptr || std::string(root_dir).empty()) {
        std::cerr << "IMPL_PATH is invalid." << std::endl;
        exit(1);
    }
    path = root_dir;

    if (access(path.c_str(), F_OK) == -1) {
        std::cerr << "IMPL_PATH is unaccessible." << std::endl;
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
=======

#include "HmwUnderlayMessage.hpp"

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
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->timestamp(_timestamp);
}
int32_t& HmwUnderlayMessage::timestamp() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->timestamp();
}

void HmwUnderlayMessage::seq(int32_t _seq)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->seq(_seq);
}
int32_t& HmwUnderlayMessage::seq()
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->seq();
}

void HmwUnderlayMessage::data(const std::vector<uint8_t>& _data)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->data(_data);
}
void HmwUnderlayMessage::data(std::vector<uint8_t>&& _data)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->data(_data);
}
const std::vector<uint8_t>& HmwUnderlayMessage:: data() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->data();
}

void HmwUnderlayMessage::datatype(const std::vector<uint8_t>& _datatype)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->datatype(_datatype);
}
void HmwUnderlayMessage::datatype(std::vector<uint8_t>&& _datatype)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->datatype(_datatype);
}
const std::vector<uint8_t>& HmwUnderlayMessage::datatype() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->datatype();
}

void HmwUnderlayMessage::seq_num(uint64_t _seq_num)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->seq_num(_seq_num);
}
uint64_t& HmwUnderlayMessage::seq_num()
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->seq_num();
}

void HmwUnderlayMessage::sender_id(const std::vector<uint8_t>& _sender_id)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->sender_id(_sender_id);
}
void HmwUnderlayMessage::sender_id(std::vector<uint8_t>&& _sender_id)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->sender_id(_sender_id);
}
const std::vector<uint8_t>& HmwUnderlayMessage::sender_id() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->sender_id();
}

void HmwUnderlayMessage::spare_id(const std::vector<uint8_t>& _spare_id)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->spare_id(_spare_id);
}
void HmwUnderlayMessage::spare_id(std::vector<uint8_t>&& _spare_id)
{
    dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->spare_id(_spare_id);
}
const std::vector<uint8_t>& HmwUnderlayMessage::spare_id() const
{
    return dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_)->spare_id();
}

HmwUnderlayMessage::~HmwUnderlayMessage()
{
    if (!loaded_flag_.load()) {
        std::cerr << "[HmwUnderlayMessage]: "
                  << "HmwUnderlayMessage lib has not been loaded." << std::endl;
        return;
    }
    destroy_func_(dynamic_cast<HmwVirtualUnderlayMessage*>(data_impl_));
}

void HmwUnderlayMessage::Enable()
{
    if (loaded_flag_.load()) {
        return;
    }

    const char* root_dir = getenv("IMPL_PATH");
    std::string path;
    if (root_dir == nullptr || std::string(root_dir).empty()) {
        std::cerr << "IMPL_PATH is invalid." << std::endl;
        exit(1);
    }
    path = root_dir;

    if (access(path.c_str(), F_OK) == -1) {
        std::cerr << "IMPL_PATH is unaccessible." << std::endl;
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
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
