#include <iostream>
#include <string.h>
#include "HelloWorldWriter.h"
#include "HelloWorldReader.h"
#include "ConfigParse.h"

enum ParseResult
{
    SUCCESS,
    FAILURE
};

enum NodeType
{
    UNDEFINED,
    PUBLISHER,
    SUBSCRIBER
};

struct ParsedArguments
{
    NodeType node_type;
    std::string cfg_path;
    uint32_t sensor_id;
    uint32_t num_of_instances;
    std::string topic_name;
    uint32_t data_byte;
    uint32_t sample_count;
    uint32_t sleep_time;
    uint32_t final_sleep;
    bool wait;
    uint32_t rec_limit;
    ParseResult parse_result;
};

inline bool exists(const std::string& name)
{
    if (FILE* file = fopen(name.c_str(), "r")) {
        fclose(file);
        return true;
    }
    else {
        return false;
    }
}

inline ParsedArguments parse_arguments(int argc, char* argv[])
{
    ParsedArguments parsed_arguments;
    parsed_arguments.node_type = NodeType::UNDEFINED;
    parsed_arguments.cfg_path = "config.json";
    parsed_arguments.sensor_id = 0;
    parsed_arguments.num_of_instances = 1;
    parsed_arguments.topic_name = "HelloWorld";
    parsed_arguments.data_byte = 60000;
    parsed_arguments.sample_count = (std::numeric_limits<uint32_t>::max)();
    parsed_arguments.sleep_time = 1000;
    parsed_arguments.final_sleep = 0;
    parsed_arguments.wait = false;
    parsed_arguments.rec_limit = (std::numeric_limits<uint32_t>::max)();
    parsed_arguments.parse_result = ParseResult::SUCCESS;

    int arg_count = 1;
    bool print_help = false;

    while (arg_count < argc) {
        if (strcmp(argv[arg_count], "-h") == 0 || strcmp(argv[arg_count], "--help") == 0) {
            std::cout << "List of arguments.\n" << std::endl;
            print_help = true;
            parsed_arguments.parse_result = ParseResult::FAILURE;
            break;
        }
        else if (strcmp(argv[arg_count], "-n") == 0 ||
                 strcmp(argv[arg_count], "--node-type") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Node type is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else if (strcmp(argv[arg_count + 1], "pub") == 0 ||
                     strcmp(argv[arg_count + 1], "publisher") == 0) {
                parsed_arguments.node_type = NodeType::PUBLISHER;
            }
            else if (strcmp(argv[arg_count + 1], "sub") == 0 ||
                     strcmp(argv[arg_count + 1], "subscriber") == 0) {
                parsed_arguments.node_type = NodeType::SUBSCRIBER;
            }
            else {
                std::cout << "Node type needs to be assigned as a 'publisher' or 'subscriber'"
                          << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            arg_count += 2;
        }
        else if (strcmp(argv[arg_count], "-c") == 0 ||
                 strcmp(argv[arg_count], "--config-path") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Configuration file is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else {
                parsed_arguments.cfg_path = argv[arg_count + 1];
                if (!exists(parsed_arguments.cfg_path)) {
                    std::cout << "Configuration file does not exist or the path is wrong"
                              << std::endl;
                    parsed_arguments.parse_result = ParseResult::FAILURE;
                    break;
                }
            }
            arg_count += 2;
        }
        else if (strcmp(argv[arg_count], "-id") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Sensor id is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else {
                parsed_arguments.sensor_id = atoi(argv[arg_count + 1]);
            }
            arg_count += 2;
        }
        else if (strcmp(argv[arg_count], "-k") == 0 ||
                 strcmp(argv[arg_count], "--number-of-keys") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Number of instances is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else {
                parsed_arguments.num_of_instances = atoi(argv[arg_count + 1]);
            }
            arg_count += 2;
        }
        else if (strcmp(argv[arg_count], "-t") == 0 ||
                 strcmp(argv[arg_count], "--topic-name") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Topic name is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else {
                parsed_arguments.topic_name = argv[arg_count + 1];
            }
            arg_count += 2;
        }
        else if (strcmp(argv[arg_count], "-b") == 0 ||
                 strcmp(argv[arg_count], "--data-byte") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Data byte is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else {
                parsed_arguments.data_byte = atoi(argv[arg_count + 1]);
            }
            arg_count += 2;
        }
        else if (strcmp(argv[arg_count], "-s") == 0 ||
                 strcmp(argv[arg_count], "--sample-count") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Sample count is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else {
                parsed_arguments.sample_count = atoi(argv[arg_count + 1]);
            }
            arg_count += 2;
        }
        else if (strcmp(argv[arg_count], "-d") == 0 ||
                 strcmp(argv[arg_count], "--sleep-duration") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Sleep time is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else {
                parsed_arguments.sleep_time = atoi(argv[arg_count + 1]);
            }
            arg_count += 2;
        }
        else if (strcmp(argv[arg_count], "-f") == 0 ||
                 strcmp(argv[arg_count], "--final-sleep") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Final sleep time is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else {
                parsed_arguments.final_sleep = atoi(argv[arg_count + 1]);
            }
            arg_count += 2;
        }
        else if (strcmp(argv[arg_count], "-w") == 0 || strcmp(argv[arg_count], "--wait") == 0) {
            parsed_arguments.wait = true;
            arg_count += 1;
        }
        else if (strcmp(argv[arg_count], "-l") == 0 ||
                 strcmp(argv[arg_count], "--rec-limit") == 0) {
            if (arg_count + 1 == argc) {
                std::cout << "Number of samples to be received is missed" << std::endl;
                parsed_arguments.parse_result = ParseResult::FAILURE;
                break;
            }
            else {
                parsed_arguments.rec_limit = atoi(argv[arg_count + 1]);
            }
            arg_count += 2;
        }
        else {
            std::cout << "Wrong arguments. Please check optional arguments as below.\n"
                      << std::endl;
            print_help = true;
            parsed_arguments.parse_result = ParseResult::FAILURE;
            break;
        }
    }

    if (print_help) {
        std::cout
            << "Usage:\n"
               "    -n, --node-type        <string>      Type of application node\n"
               "                                         Values: publisher, pub, subscriber, sub\n"
               "                                         Default: undefined\n"
               "    -c, --config-path      <string>      Path of configuration file\n"
               "                                         Default: ./config.json\n"
               "    -t, --topic-name       <string>      Topic name that is used to match writer "
               "and reader\n"
               "                                         Default: HelloWorld\n"
               "    -id                    <int>         Sensor id that will be used as the key of "
               "datatype\n"
               "                                         ONLY effective on Writer"
               "                                         Default: 0\n"
               "    -k, --number-of-keys   <int>         Number of keys (instances) that are sent "
               "by writer\n"
               "                                         ONLY effective on Writer"
               "                                         Default: 1\n"
               "    -b, --data-byte        <int>         The size of data to be sent (byte)\n"
               "                                         ONLY effective on Writer"
               "                                         Default: 60000\n"
               "    -s, --sample-count     <int>         Number of samples to be sent or received\n"
               "                                         ONLY effective on Writer"
               "                                         Default: infinite\n"
               "    -d, --sleep-duration   <int>         The interval between two samples to be "
               "sent (millisecond)\n"
               "                                         ONLY effective on Writer"
               "                                         Default: 1000\n"
               "    -f, --final-sleep      <int>         The duration to be spent after all data "
               "samples have been sent (millisecond)\n"
               "                                         ONLY effective on Writer"
               "                                         Default: 0\n"
               "    -w, --wait             <bool>        Whether to wait for matched endpoints "
               "before sending data\n"
               "                                         ONLY effective on Writer"
               "                                         Default: false\n"
               "    -l, --rec-limit        <int>         Total number of samples to be received\n"
               "                                         ONLY effective on Reader"
               "                                         Default: infinite\n"
            << std::endl;
    }

    return parsed_arguments;
}

int main(int argc, char* argv[])
{
    ParsedArguments arguments = parse_arguments(argc, argv);

    if (arguments.parse_result == ParseResult::FAILURE)
        return 0;

    ConfigParse::GetInstance()->LoadCfgFile(arguments.cfg_path);

    try {
        switch (arguments.node_type) {
            case NodeType::PUBLISHER: {
                // Create an instance of datawriter to send data
                HelloWorldWriter data_writer;
                if (data_writer.init(arguments.topic_name)) {
                    data_writer.run(arguments.sensor_id,
                                    arguments.num_of_instances,
                                    arguments.data_byte,
                                    arguments.sample_count,
                                    arguments.sleep_time,
                                    arguments.final_sleep,
                                    arguments.wait);
                }
                break;
            }
            case NodeType::SUBSCRIBER: {
                // Create an instance of datareader to receive data
                HelloWorldReader data_reader;
                if (data_reader.init(arguments.topic_name)) {
                    data_reader.run(arguments.rec_limit);
                }
                break;
            }
        }
    }
    catch (const std::exception& ex) {
        std::cerr << "Exception in run(): " << ex.what() << std::endl;
        return 0;
    }
    return 0;
}
