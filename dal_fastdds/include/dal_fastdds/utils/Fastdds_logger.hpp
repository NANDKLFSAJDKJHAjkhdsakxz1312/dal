#ifndef __INIT_FASTRTPS_LOGGRT__
#define __INIT_FASTRTPS_LOGGRT__
#include <fastdds/dds/log/Log.hpp>
#include <fastdds/dds/log/FileConsumer.hpp>
#include <string>
#include <regex>
#include <cstdlib>
#include <iomanip>

using namespace eprosima::fastdds::dds;

void init_fastdds_logger()
{
    static bool init = false;

    const char* log_enable_env = std::getenv("DAL_FASTDDS_LOG_ENABLE");
    if (log_enable_env == nullptr || std::string(log_enable_env) != "true") {
        return;
    }

    if (!init) {
        init = true;

        std::string log_path;
        const char* log_path_env = std::getenv("DAL_FASTDDS_LOG_PATH");
        if (log_path_env != nullptr) {
            log_path = std::string(log_path_env);
        } else {
            auto now = std::chrono::system_clock::now();
            std::time_t now_time = std::chrono::system_clock::to_time_t(now);
            std::stringstream ss;
            ss << "/tmp/dal_fastdds_log_" << std::put_time(std::localtime(&now_time), "%Y%m%d_%H%M%S") << ".txt";
            log_path = ss.str();
        }
        std::cout << "set fastdds log: " << log_path << std::endl;
        Log::ClearConsumers();
        std::unique_ptr<FileConsumer> file_consumer(new FileConsumer(log_path));
        Log::RegisterConsumer(std::move(file_consumer));
        Log::ReportFilenames(false);
        Log::ReportFunctions(false);
        Log::SetVerbosity(Log::Kind::Warning);
    }
}

#endif  // __INIT_FASTRTPS_LOGGRT__