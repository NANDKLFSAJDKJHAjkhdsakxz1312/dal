# Dal User Guide

## 简介

dal (DDS Abstract Layer)提供了一组基于DDS协议(v1.4)的抽象接口和数据结构，为用户提供基于“发布/订阅模型”的通信功能中间件。用户可通过指定环境变量切换DDS底层实现，当前版本支持的DDS实现包括：

- fastdds (v2.6.1)
- cyclonedds (0.10.3, C version)
- rticonnext dds (6.1.1, C version)

## 目录结构

```txt
dal
├── dal                      # 抽象层接口，数据结构定义。编译生成libdal.so，对app提供依赖
├── dal_fastdds              # 抽象层fastdds实现。编译生成libdal_fastdds.so
├── dal_cyclonedds           # 抽象层CycloneDDS实现。编译生成libdal_cyclonedds.so
├── dal_rticonnextdds        # 抽象层RTI Connext DDS实现。编译生成libdal_cyclonedds.so
├── dal_msg                  # 提供对自定义消息类型的支持，针对每个DDS实现都会生成相应的动态库
├── dal_dmabufheap           # dal接入C1200统一内存管理所需源码
├── TestCases                # 简单的发布订阅通信case
└── CMakeLists.txt
```

## 开发指南

Linux平台上，需要确保bst-hanhai-dal的包安装到单板或者sdk上，下面以1.4.2.0版本为例，该模块对应的软件包及其依赖包如下：

| 包类型         | 包名                                                         |
| -------------- | ------------------------------------------------------------ |
| 普通包         | bst-hanhai-dal_1.4.2.0-r0_aarch64.bpk                        |
| 开发包         | bst-hanhai-dal-dev_1.4.2.0-r0_aarch64.bpk                    |
| demo包         | bst-hanhai-dal-demo_1.4.2.0-r0_aarch64.bpk                   |
| 代码生成工具包 | bst-hanhai-dal-generator_1.4.2.0-r0_aarch64.bpk              |
| Security包     | bst-hanhai-dal-securiy_1.4.2.0-r0_aarch64.bpk                |
| 依赖包         | fastcdr (>= 1.0.21.0)                                                                                                        hanhai-cyclonedds (>= 0.10.3.0)                                                                                              hanhai-dal-rticonnextdds (>= 1.3.2.10)                                                                                       hanhai-fastdds (>= 2.6.2.4)                                                                                                  hanhai-libdmabufheap (>= 1.2.2.0)                                                                                                                                                                                                  libtinyxml2-7 (>= 7.0.1) |



使用dal的应用程序，需要依赖`libdal.so`共享库，引入dal头文件和自定义消息类型的头文件，可参考dal提供的demo：`TestCases/HelloWorld`

## 构建

在该项目路径下，执行

```shell
mkdir build
cd build
cmake ..
make && make install
```

默认情况下不会编译dal_rticonnextdds，在CI构建时，dal_rticonnextdds通过共享库的方式直接提供。如需编译，需在SDK中安装RTI软件（见”安装rticonnextdds“章节）后，在cmake命令加入参数

```shell
cmake -DBUILD_RTIDDS=1 ..
```

从源码仓库编译时，默认情况下不会启动dmabufheap（C1200统一内存管理）功能，若要启用，在cmake命令加入参数。而`bst-hanhai-dal`包中默认已经启用

```shell
cmake -DDAL_ENABLE_DMABUFHEAP=ON ..
```

## 自定义消息类型

使用自定义消息类型功能，需安装`dal-generator`包。`dal-generator`是`dal`中自定义消息类型的工具，用户可以编写`idl`文件，然后使用`dal-generator`生成`dal`可以使用的，代表消息类型的头文件和共享库。

### idl文件定义

> 1. 本方案中，用package的方式管理具有相关性的一类消息类型，即相关联的一系列消息类型可以定义在同一个package内。生成代码后打包共享库的粒度也是package，这样可以减少生成共享库的数量
>
> 1. package和消息类型名之间固定增加命名空间`msg`

本示例说明：

1. 定义了一个存放消息类型的package，名为`my_package`
2. 两个消息类型：`AllType`和`AllTypeUnder`，前者嵌套后者，它们定义在：

> // ${dir}为用户存放消息类型package的任意路径
>
> ${dir}/my_package/msg/AllType.idl
>
> ${dir}/my_package/msg/AllTypeUnder.idl

定义idl时，需固定加上**package名**和**msg**两个module域，这和他们的目录结构保持一致。

**AllType.idl**

```idl
#include "my_package/msg/AllTypeUnder.idl"

module my_package {
  module msg {
    struct AllType {
      boolean bo;
      octet by;
      uint8 ch;
      float f32;
      double f64;
      int8 i8;
      int16 i16;
      int32 i32;
      int64 i64;
      uint8 u8;
      uint16 u16;
      uint32 u32;
      uint64 u64;
      string str;
      uint8 u8_arr[5];
      sequence<uint8> unbound_u8_arr;
      my_package::msg::AllTypeUnder under;
    };
  };
};

```

**AllTypeUnder.idl**

```idl
module my_package {
  module msg {
    struct AllTypeUnder {
      string name;
      sequence<int32> un_int_arr;
    };
  };
};
```

### 代码生成——在ADAS或DB平台使用

1. 在SDK中安装`dal-generator`安装包
2. 在SDK中进入`dal-generator`目录内，通常为

```shell
cd /opt/bstos/linux-23/sysroots/aarch64-bst-linux/usr/bin/dal-generator/dal_msg_gen
```

3. 设置环境变量，指定python路径

```shell
export PYTHONPATH=/opt/bstos/linux-23/sysroots/aarch64-bst-linux/usr/lib/python3.7/site-packages
```

3. 执行python脚本，生成代码

- 参数1：main.py，代码生成的python脚本
- 参数2：用户存放消息类型package的路径

```shell
// ${dir}为用户存放消息类型package的路径
python3 main.py ${dir}/my_package
```

4. 如果执行成功，将会看到生成头文件和共享库

   - 头文件

     生成路径：`dal-generator/dal_msg_gen/build/{package名}/dalidl_generator_cpp`

     一个package中定义的所有idl,都存放在以package命名的路径下：

     ![image-20230810173433605](./images/gen_header.png)

     使用方式：用户将以package名的目录拷贝到自己的项目路径下，在cmake中包含目录即可

   - 共享库

     生成路径：`dal-generator/dal_msg_gen/build/{package名}/build`

     共享库包含3个：

     ```
     lib${package名}__dalidl_typesupport_cpp.so
     lib${package名}__dalidl_typesupport_fastrtps_cpp.so
     lib${package名}__dalidl_typesupport_introspection_cpp.so
     ```

     ![image-20230810173004362](./images/gen_lib.png)

     使用方式：用户将生成的共享库拷贝到应用程序同一目录，或者拷贝到/usr/lib下即可

   - 用户使用

     如果用户希望使用此消息类型，只需在cmake文件中包含头文件目录，并将生成的共享库拷贝到应用程序同一目录，或者拷贝到`${LD_LIBRARY_PATH}`中包含的路径下即可。

     1. cmake

        ```cmake
        // 比如用户将生成的以package命名的头文件目录放到了${header_dir}下
        target_include_directories(user_app PUBLIC 
            ${header_dir}）
        ```

     2. 头文件依赖

        include对应package中的指定消息类型，即可使用此消息对象

        ```c++
        #include "my_package/msg/all_type.hpp"
        #include "my_package/msg/all_type_under.hpp"
        
        ...
        my_package::msg::AllType msg;
        msg.str = "AllType";
        msg.unbound_u8_arr = std::vector<uint8_t>(data_size, 8);
        msg.under.name = "AllTypeUnder";
        msg.under.un_int_arr = std::vector<int32_t>(1, 8);
        ...
        ```

### 代码生成——在IVI平台使用

1. 登陆Android编译服务器，进入安卓工程根目录`AOSP`，执行脚本

   > source build/envsetup.sh && lunch bst_c1200_aaos-userdebug

2. 进入`dal/dal_msg_gen`目录，通常为`${AOSP}/vendor/bst/soa/DAL/dal/dal_msg_gen`

3. 执行shell脚本，并指定定义消息类型的package的目录

   > ```
   > source android_main.sh ${package目录}
   > ```

4. 等待脚本执行完成，

   1. 所需h文件在`dal/dal_msg_gen/build/${pkg_name}/dalidl_generator_cpp`中
   2. 所需共享库在`dal/dal_msg_gen/build/${pkg_name}/libs`中

   以package_name为`test_pkg`为例

   ![image-20240730110939019](./images/ivi_msg_gen.png)

## 发布/订阅demo

源码目录位于：`${dal项目路径}/TestCases/HelloWorld`

### talker

测试程序使用方式：

```shell
// size: 默认消息对象AllAtype中可变数组包含的字节数目，可用于控制发送msg的size大小
// freq：发送频率，单位为Hz
./dal_testcase_talker size freq
```

源码：

```c++
int main(int argc, char* argv[])
{
    // 创建particiapnt，指定domainId=20，使用默认qos，不设置listener监听任何事件
    dal_domain_participant_t* part =
        dal_create_domain_participant(20, DAL_PARTICIPANT_QOS_DEFAULT, NULL, 0);

    // 创建publisher，使用默认qos，不设置listener监听任何事件
    dal_publisher_t* pub =
        dal_domain_participant_create_publisher(part, DAL_PUBLISHER_QOS_DEFAULT, NULL, 0);

    // 获取消息类型my_package::msg::AllType的TypeSupport对象（固定用法），并将其注册到participant上
    dal_type_support_t* ts =
        dal_create_type_support((void*)(my_package::msg::AllType::FullyQualifiedName()));
    dal_type_support_register_type(ts, part, dal_type_support_get_type_name(ts));

    // 创建topic，需传入topic名（用户自定义），类型名（通过api获取），使用默认qos，不设置listener监听任何事件
    dal_topic_t* topic = dal_domain_participant_create_topic(part,
                                                             "HelloWorldTopic",
                                                             dal_type_support_get_type_name(ts),
                                                             DAL_TOPIC_QOS_DEFAULT,
                                                             nullptr,
                                                             0);

    // 通过create_default_datawriter_qos获取默认的datawriter的QoS策略对象，自行设置
    dal_datawriter_qos_t* d_qos = dal_create_default_datawriter_qos();
    d_qos->durability.kind = DAL_TRANSIENT_LOCAL_DURABILITY_QOS;
    d_qos->history.kind = DAL_KEEP_ALL_HISTORY_QOS;
    d_qos->history.depth = 10;
    d_qos->reliability.kind = DAL_RELIABLE_RELIABILITY_QOS;
    d_qos->reliability.max_blocking_time = {10, 0};

    // 创建datawriter，指定topic，使用自定义的QoS策略，不设置listener监听任何事件
    dal_datawriter_t* writer =
        dal_publisher_create_datawriter(pub, topic, d_qos, NULL, DAL_ANY_STATUS);

    int data_size = 1024;
    if (argc >= 2) {
        data_size = atof(argv[1]);
    }

    double speed = 1;
    if (argc >= 3) {
        speed = atof(argv[2]);
    }

    // 设置消息对象内容
    my_package::msg::AllType msg;
    msg.str = "AllType";
    msg.unbound_u8_arr = std::vector<uint8_t>(data_size, 8);
    msg.under.name = "AllTypeUnder";
    msg.under.un_int_arr = std::vector<int32_t>(1, 8);

    // 周期发送
    while (true) {
        auto ret = dal_datawriter_write(writer, &msg, {0, 0, 0, 0});
        std::cout << "[talker]: send msg, i16: " << msg.i16
                  << ", str:" << msg.str << ", unbound_u8_arr's size: " << msg.unbound_u8_arr.size()
                  << std::endl;
        msg.i16 += 1;
        std::this_thread::sleep_for(std::chrono::milliseconds(int(1000 / speed)));
    }

    // 按照“先创建，后删除”的顺序，删除创建的entity
    dal_delete_datawriter_qos(d_qos);
    dal_publisher_delete_datawriter(pub, writer);
    dal_domain_participant_delete_topic(part, topic);
    dal_delete_type_support(ts);
    dal_domain_participant_delete_publisher(part, pub);
    dal_delete_domain_participant(part);
}
```

### listener

测试程序使用方式：

```shell
./dal_testcase_listener
```

源码（仅分析创建datareader的过程）

```c++
...
// 创建datareader的listener callbacks对象，并初始化为0。
dal_datareader_listener_callbacks_t reader_callbacks = { };

// 设置reader监听on_data_available事件的回调函数
reader_callbacks.on_data_available = &on_data_available_callback;

// 创建datareader的listener对象
dal_datareader_listener_t* reader_listener = dal_create_datareader_listener(reader_callbacks);

// 获取一个datareader的默认QoS策略，可自行设置
dal_datareader_qos_t* d_qos = dal_create_default_datareader_qos();
d_qos->durability.kind = DAL_TRANSIENT_LOCAL_DURABILITY_QOS;
d_qos->history.kind = DAL_KEEP_ALL_HISTORY_QOS;
d_qos->history.depth = 10;
d_qos->reliability.kind = DAL_RELIABLE_RELIABILITY_QOS;
d_qos->reliability.max_blocking_time = {10, 0};

// 创建DataReader，传入listener对象，只要在callbacks中设置了相应的事件处理函数，便可在事件发生时调用
dal_datareader_t* reader =
    dal_subscriber_create_datareader(sub, topic, d_qos, reader_listener, DAL_ANY_STATUS);
```

datareader监听on_data_available事件的回调函数定义：

```c++
void on_data_available_callback(dal_datareader_t* reader, void* data)
{
    dal_sample_info_t info;
    my_package::msg::AllType msg;

    if (dal_datareader_take_next_sample(reader, &msg, &info) == DAL_RETCODE_OK) {
        if (info.valid_data == 1) {
            std::cout << "[lisener]: recv msg, i16: " << msg.i16 << ", str: " << msg.str
                      << ", unbound_u8_arr's size: " << msg.unbound_u8_arr.size() << std::endl;
        }
    } else {
        std::cout << "[lisener]: recv msg failed" << std::endl;
    }
}
```

## 服务/请求demo

### service

测试程序使用方式：

```shell
./dal_testcase_service
```

源码：

```c++
// 定义当service接收到request时的callback。其中参数user_data在service设置callback时传入，可传入任意类型的指针，在callback中转换为对应类型指针即可。本案例中将dal_service_t*类型的指针传入，在callback中恢复为dal_service_t*类型
void on_request_callback(const void* user_data)
{
    dal_service_t* service = (dal_service_t*)user_data;
    my_package::msg::AllType request;
    dal_service_info_t header;
    bool taken;

    // service获取request
    dal_ret_t ret = dal_service_take_request(service, &header, &request, &taken);
    if (ret != DAL_RETCODE_OK) {
        std::cout << "take request failed" << std::endl;
        return;
    } else {
        std::cout << "request received" << std::endl;
        std::cout << "    request.i8 = " << (int32_t)request.i8 << std::endl;
        std::cout << "    request.i16 = " << request.i16 << std::endl;
        std::cout << "    request.i32 = " << request.i32 << std::endl;
        std::cout << "    request.i64 = " << request.i64 << std::endl;
        std::cout << "    request.u8 = " << (int32_t)request.u8 << std::endl;
        std::cout << "    request.u16 = " << request.u16 << std::endl;
        std::cout << "    request.u32 = " << request.u32 << std::endl;
        std::cout << "    request.u64 = " << request.u64 << std::endl;
        std::cout << "    request.f32 = " << request.f32 << std::endl;
        std::cout << "    request.f64 = " << request.f64 << std::endl;
        std::cout << "    request.str = " << request.str << std::endl;
    }

    // 仅当taken为true表示service获取request成功
    if (taken) {
        request.i8 = request.i8 + 1;
        request.i16 = request.i16 + 1;
        request.i32 = request.i32 + 1;
        request.i64 = request.i64 + 1;
        request.u8 = request.u8 + 1;
        request.u16 = request.u16 + 1;
        request.u32 = request.u32 + 1;
        request.u64 = request.u64 + 1;
        request.f32 = request.f32 + 1;
        request.f64 = request.f64 + 1;
        request.str = "response";
        // service发送response。需使用获取请求时传出的dal_service_info_t，此举保证了response只会发送给那些发起request的client,而非所有client
        ret = dal_service_send_response(service, &header.request_id, &request);
        if (ret != DAL_RETCODE_OK) {
            std::cout << "send response failed" << std::endl;
        } else {
            std::cout << "send response success." << std::endl;
        }
    }
}

int main(int argc, char* argv[])
{
	...
    // create participant
    dal_domain_participant_t* part = dal_create_domain_participant_with_profile(
        20, DAL_PARTICIPANT_QOS_DEFAULT, "dal_testcase_participant_profile", NULL, 0);

    // register type
    dal_type_support_t* ts =
        dal_create_type_support((void*)(my_package::msg::AllType::FullyQualifiedName()));
    dal_type_support_register_type(ts, part, dal_type_support_get_type_name(ts));

    // 创建service。service的request类型和response类型都需要先创建dal_type_support_t，并注册到domain_participant上。
    dal_service_t* service =
        dal_domain_participant_create_service(part,
                                              "HelloWorldService",
                                              dal_type_support_get_type_name(ts),
                                              dal_type_support_get_type_name(ts),
                                              DAL_DATAREADER_QOS_DEFAULT,
                                              DAL_DATAWRITER_QOS_DEFAULT);

    if (!service) {
        std::cout << "create service failed" << std::endl;
        return -1;
    }

    // 为service设置接收到request时的callback。参数3可传入任意类型的指针，在callback中使用
    dal_service_set_on_request_callback(service, on_request_callback, service);

    while (!g_signal_received) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        std::cout << "service running..." << std::endl;
    }

    dal_delete_type_support(ts);
    dal_domain_participant_delete_service(part, service);
    dal_delete_domain_participant(part);
}
```

### client

测试程序使用方式：

```shell
./dal_testcase_client
```

源码：

```c++
// 定义当client接收到response时的callback。其中参数user_data在client设置callback时传入，可传入任意类型的指针，在callback中转换为对应类型指针即可。本案例中将dal_client_t*类型的指针传入，在callback中恢复为dal_client_t*类型
void on_response_callback(const void* user_data)
{
    dal_client_t* client = (dal_client_t*)user_data;

    dal_service_info_t header;
    my_package::msg::AllType response;
    bool taken = false;
    dal_ret_t ret = dal_client_take_response(client, &header, &response, &taken);
    if (DAL_RETCODE_OK != ret) {
        std::cout << "take response failed, ret: " << ret << std::endl;
        return;
    }

    if (taken) {
        std::cout << "response taken:" << std::endl;
        std::cout << "    response.i8 = " << (int32_t)response.i8 << std::endl;
        std::cout << "    response.i16 = " << response.i16 << std::endl;
        std::cout << "    response.i32 = " << response.i32 << std::endl;
        std::cout << "    response.i64 = " << response.i64 << std::endl;
        std::cout << "    response.u8 = " << (int32_t)response.u8 << std::endl;
        std::cout << "    response.u16 = " << response.u16 << std::endl;
        std::cout << "    response.u32 = " << response.u32 << std::endl;
        std::cout << "    response.u64 = " << response.u64 << std::endl;
        std::cout << "    response.f32 = " << response.f32 << std::endl;
        std::cout << "    response.f64 = " << response.f64 << std::endl;
        std::cout << "    response.str = " << response.str << std::endl;
    }
}

int main(int argc, char* argv[])
{
    ...
    // create participant
    dal_domain_participant_t* part = dal_create_domain_participant_with_profile(
        20, DAL_PARTICIPANT_QOS_DEFAULT, "dal_testcase_participant_profile", NULL, 0);

    // register type
    dal_type_support_t* ts =
        dal_create_type_support((void*)(my_package::msg::AllType::FullyQualifiedName()));
    dal_type_support_register_type(ts, part, dal_type_support_get_type_name(ts));

    // 创建client。client的request类型和response类型都需要先创建dal_type_support_t，并注册到domain_participant上。
    dal_client_t* client =
        dal_domain_participant_create_client(part,
                                              "HelloWorldService",
                                              dal_type_support_get_type_name(ts),
                                              dal_type_support_get_type_name(ts),
                                              DAL_DATAWRITER_QOS_DEFAULT,
                                              DAL_DATAREADER_QOS_DEFAULT);

    if (!client) {
        std::cout << "create client failed" << std::endl;
        return -1;
    }

    // 为client设置接收到response时的callback。参数3可传入任意类型的指针，在callback中使用
    dal_client_set_on_response_callback(client, on_response_callback, client);

    // waiting for server is ready.
    while (true) {
        bool ready = false;
        dal_client_check_server_is_available(client, &ready);
        if (ready) {
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        std::cout << "wating for server..." << std::endl;
    }

    int32_t cnt = 0;
    my_package::msg::AllType request;
    while (!g_signal_received) {
        request.i8 = cnt;
        request.i16 = cnt;
        request.i32 = cnt;
        request.i64 = cnt;
        request.u8 = cnt;
        request.u16 = cnt;
        request.u32 = cnt;
        request.u64 = cnt;
        request.f32 = cnt;
        request.f64 = cnt;
        request.str = "request";
        
        // client发送request
        dal_ret_t ret = dal_client_send_request(client, &request);
        if (ret != DAL_RETCODE_OK) {
            std::cout << "send request failed, ret: " << ret << std::endl;
        } else {
            std::cout << "send request success" << std::endl;
        }
        cnt++;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    dal_delete_type_support(ts);
    dal_domain_participant_delete_client(part, client);
    dal_delete_domain_participant(part);
}
```

## 切换DDS实现

### 切换方式

通过环境变量`DAL_IMPLEMENTATION`指定dds实现，目前支持3种实现。如果不指定，或者指定了非法值，将会使用默认实现fastdds。

- fastdds（默认）
- cyclonedds
- rticonnextdds

示例：

1. 运行程序的同时指定环境变量（仅本次程序运行阶段有效）

   ```shell
   DAL_IMPLEMENTATION=cyclonedds ./dal_testcase_listener
   ```

2. 在终端级别指定环境变量（终端关闭后失效）

   ```shell
   export DAL_IMPLEMENTATION=cyclonedds
   ./dal_testcase_listener
   ```

### 优先级

> 当前目录下的dal实现层共享库 > `${LD_LIBRARY_PATH}`/dal实现层共享库。

比如用户如果指定`DAL_IMPLEMENTATION=cyclonedds`，且在`/userdata/user`下执行`dal_testcase_listener`程序，则会优先查找`/userdata/user`是否存在`libdal_cyclonedds.so`共享库，没有的话再去查找``${LD_LIBRARY_PATH}``下是否有此共享库。如果都没找到，进程将会直接结束。

### 当前支持

1. 发布/订阅通信支持：fastdds, cyclonedds, rticonnextdds
2. 服务/请求通信支持：fastdds

### 安装rticonnextdds

由于rti connextdds需要安装后使用，并且需要licence才能使用共享库，本章节将介绍使用方法。

#### 安装程序

在sdk中安装rti connextdds 6.1.1分为两个步骤：

1. 安装rti_connext_dds的x64程序
2. 安装rti_connext_dds的arm补丁

##### 安装rti_connext_dds的x64程序

运行安装程序：

```
./rti_connext_dds-6.1.1-lm-x64Linux4gcc7.3.0.run
```

![image-20230816181707988](./images/rti_install_01.png)

选择安装路径：

![image-20230816181727922](./images/rti_install_02.png)

![image-20230816181903643](./images/rti_install_03.png)

安装完成后，安装路径中的目录结构如图

![image-20230816181935397](./images/rti_install_04.png)

##### 安装rti_connext_dds的arm补丁

arm补丁文件为rti_connext_dds-6.1.1-lm-target-armv8Linux4gcc7.3.0.rtipkg

执行命令安装补丁：

```shell
 {rti安装目录前缀}/rti_connext_dds-6.1.1/bin/rtipkginstall rti_connext_dds-6.1.1-lm-target-armv8Linux4gcc7.3.0.rtipkg
```

安装完成后，请检查`{rti安装目录前缀}/rti_connext_dds-6.1.1/lib`下有`armv8Linux4gcc7.3.0/`目录，以确认arm补丁是否安装成功。

#### licence申请

在购买正式版之前，用户可以申请使用版licence。申请步骤为：

https://www.rti.com/products

![image-20230817094013426](./images/rti_01.png)

填写此表单，就会将licence发到邮箱里：

![](./images/rti_02.png)

#### sdk中使用

在sdk中主要用于编译依赖了rti connextdds的应用程序。如果编译过程中依赖了rtidds的共享库或者头文件，都需要执行下列步骤。

1. 运行rti的脚本

无需将头文件和共享库拷贝到sdk中，只需source rti的脚本：

```shell
source ~/rti_connext_dds-6.1.1/resource/scripts/rtisetenv_armv8Linux4gcc7.3.0.bash
```

2. 编译
3. 将licence拷贝到应用程序同级目录，即可使用

#### A1000上使用

在A1000中主要用于运行依赖了rti connextdds的应用程序。

1. 将下列3个共享库拷贝到A1000的/usr/lib下，或者应用程序同级目录下
   1. ${rti安装路径}/lib/armv8Linux4gcc7.3.0/libnddsc.so
   2. ${rti安装路径}/lib/armv8Linux4gcc7.3.0/libnddscpp.so
   3. ${rti安装路径}/lib/armv8Linux4gcc7.3.0/libnddscore.so
2. 将licence拷贝到应用程序同级目录，即可使用

## 配置文件

dal支持使用DDS原生的配置文件，其中

1. fastdds和rticonnextdds的配置文件支持配置entity的QoS策略

   fastdds：https://fast-dds.docs.eprosima.com/en/v2.6.2/fastdds/xml_configuration/xml_configuration.html

   rticonnextdds：https://community.rti.com/static/documentation/connext-dds/6.1.1/doc/manuals/connext_dds_professional/users_manual/index.htm#users_manual/XMLConfiguration.htm#xmlconfiguration_1275484337_216998%3FTocPath%3DPart%25203%253A%2520Advanced%2520Concepts%7C19.%2520Configuring%2520QoS%2520with%2520XML%7C_____0

2. cyclonedds的配置文件支持配置

   https://cyclonedds.io/docs/cyclonedds/latest/config/config_file_reference.html#configuration-reference

### QoS配置方式

dal支持3种配置QoS的方式（仅限fastdds和rticonnextdds。cyclonedds只支持通过代码配置QoS）：

1. [env mode] 通过环境变量`DAL_CONFIG_PATH`，指定配置文件方式
2. [api mode] 通过`dal_load_config_from_path`函数，指定配置文件路径
3. [code mode] 代码中设置QoS策略对象，传入创建entity的函数，设置QoS

优先级为1 > 2 > 3。如果优先级高的方式生效，则优先级较低的方式就不会生效。

具体流程如图所示：

![image-20230811165931148](./images/conf.png)

### qos_profile

在使用方式1和方式2指定配置文件来配置qos时，配置文件中包含多个`qos_profile`配置项，每个`qos_profile`配置项都有自己的`profile_name`，在调用dal的api创建entity时，需要选择以"_with_profile"结尾的api来创建entity，并在参数中传入`profile_name`，才能让`qos_profile`在某个entity生效。

在dal的TestCases用例中，针对每种支持的DDS，提供了可使用的配置文件，用户可在此基础上进行修改后进行使用。路径位于：`${dal项目路径}/TestCases/HelloWorld/conf`。

例如，在使用`dal_fastdds`时，fastdds配置文件如下，其中定义了datawriter的`qos_profile`，并指定了`profile_name`：

![image-20230811142542777](./images/fastdds_xml.png)

那么，在创建datawriter时，如果希望此项`qos_profile`在此datawriter上生效，需要调用：

![](./images/fastdds_xml2.png)

### 启用流控

当使用dal_fastdds时，为DataWriter，Service的response_writer,Client的request_writer（这儿这本质也是DataWriter）配置流量控制功能。只需设置环境变量`DAL_FASTDDS_FLOW_CONTROLLER_CONFIG_PATH`为配置文件路径即可。

配置文件格式为xml，需要在`<flow_controllers>`中定义1个或多个`<flow_controller>`，`<flow_controller>`的属性为

1. `topic_name`：DataWriter的Topic名，如果要为Service的response_writer设置流控，就为`${Service名}Reply`，如果要为Client的request_writer设置流控，就为`${Service名}Request`
2. `scheduler`：调度策略，可在`FIFO`，`ROUND_ROBIN`，`HIGH_PRIORITY`,`PRIORITY_WITH_RESERVATION`中选择一个
3. `max_bytes_per_period`：每个流控周期允许通过的字节数
4. `period_ms`：流控周期，单位为毫秒

例如，要为以下3个DataWriter配置流控策略：

- 为Topic名为`HelloWorldTopic`的DataWriter配置流控策略`流控算法为HIGH_PRIORITY，允许每10ms通过117464字节数据`
- 为Service名为`HelloWorldService`的Service的response_writer配置流控策略`流控算法为ROUND_ROBIN，允许每1ms通过6550字节数据`
- 为Service名为`HelloWorldService`的Client的request_writer配置流控策略`流控算法为PRIORITY_WITH_RESERVATION，允许每5ms通过65530字节数据`

则配置文件为：

```xml
<?xml version="1.0" encoding="UTF-8"?>
<flow_controllers>
    <flow_controller>
        <topic_name>HelloWorldTopic</topic_name>
        <scheduler>HIGH_PRIORITY</scheduler>
        <max_bytes_per_period>117464</max_bytes_per_period>
        <period_ms>10</period_ms>
    </flow_controller>
    <flow_controller>
        <topic_name>HelloWorldServiceReply</topic_name>
        <scheduler>ROUND_ROBIN</scheduler>
        <max_bytes_per_period>6550</max_bytes_per_period>
        <period_ms>1</period_ms>
    </flow_controller>
    <flow_controller>
        <topic_name>HelloWorldServiceRequest</topic_name>
        <scheduler>PRIORITY_WITH_RESERVATION</scheduler>
        <max_bytes_per_period>65530</max_bytes_per_period>
        <period_ms>5</period_ms>
    </flow_controller>
</flow_controllers>
```

注意：只有DataWriter的publishMode.kind为ASYNCHRONOUS才能设置流控，如果已经在fastdds的qos配置文件中为某个DataWriter的publishMode.kind设置为SYNCHRONOUS，则无法再为此DataWriter设置流控。

## 启用dmabufheap

当dal运行在C1200上时，可以使用C1200的统一内存管理方案`dmabufheap`来实现跨域的消息传输，当传递的消息对象较大时，使用该方式会比DDS默认使用rtps协议拥有更短的延时和更高的带宽。建议在跨域（如ADAS/DB/IVI之间）传输大包时使用此方式。

### 使用方式

1. 在发送方和接收方均创建json配置文件，指定需要通过`dmabufheap`传递消息的Topics和Services，可指定多个Topics和Services。参考如下

```json
{
    "Topics": {
        "DmabufHeap": ["HelloWorldTopic"]
    },
    "Services": {
    	"DmabufHeap": ["HelloWorldService"]
    }
}
```

2. 在发送方和接收方均通过环境变量`DAL_TOPIC_TYPE_CONF`指定配置文件路径
3. 启动程序，即可生效

## 注意事项

### CycloneDDS传输大包

切换成CycloneDDS实现时，在传输大包（1M~10M）时，即使qos设置成了`reliable`，也可能无法保证可靠的传输，可能会发生丢包情况。解决方案如下：

1. 网络参数进行设置

   > ```shell
   > sudo sysctl -w net.core.rmem_max=2147483647
   > ```

2. 在配置文件中，在指定domain的participant配置项中设置MinimumSocketReceiveBufferSize参数，比如要传输10M的消息，可以设置为11M

   ```xml
   <?xml version="1.0" encoding="UTF-8" ?>
   <CycloneDDS xmlns="https://cdds.io/config" 
   xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" 
   xsi:schemaLocation="https://cdds.io/config https://raw.githubusercontent.com/eclipse-cyclonedds/cyclonedds/master/etc/cyclonedds.xsd">
       <Domain Id="any">
           <General>
           </General>
           <Discovery>
           </Discovery>
           <Internal>
               <MinimumSocketReceiveBufferSize>11MB</MinimumSocketReceiveBufferSize>
           </Internal>
           <Tracing>
           </Tracing>
       </Domain>
   </CycloneDDS>
   ```

### RTIConnextDDS传输大包

切换成RTIConnextDDS实现时，在传输大包（1M~10M）时，即使qos设置成了`reliable`，也可能无法保证可靠的传输，可能会发生丢包情况。解决方案如下：

1. 网络参数进行设置，比如要传输10M的消息，可以将其设置为20M（20971520）：

   > ```shell
   > sudo sysctl -w net.core.rmem_max=20971520
   > ```

2. 针对会传输大包的participant，创建时需要如下qos策略（可通过代码或配置文件的方式进行配置）。以代码方式为例，比如要传输10M的大包时，可参考以下配置设置DomainParticipantQos：

   ```c++
   // receiver_pool.buffer_size > 10M
   r_qos->receiver_pool.buffer_size = 105000000;
   
   // recv_socket_buffer_size和send_socket_buffer_size > 10M，在资源充足的情况下尽可能大
   DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
       "dds.transport.UDPv4.builtin.recv_socket_buffer_size", "30000000", DDS_BOOLEAN_FALSE);
   DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
       "dds.transport.UDPv4.builtin.send_socket_buffer_size", "30000000", DDS_BOOLEAN_FALSE);
   
   // set message_size_max larger than 10M, so large data can be transmit in shm
   // receive_buffer_size > message_size_max.
   DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
       "dds.transport.shmem.builtin.parent.message_size_max", "10500000", DDS_BOOLEAN_FALSE);
   DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
       "dds.transport.shmem.builtin.receive_buffer_size", "13107200", DDS_BOOLEAN_FALSE);
   DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
       "dds.transport.shmem.builtin.received_message_count_max", "8", DDS_BOOLEAN_FALSE);
   ```

3. o k创建DataWriter时，需要设置为异步（可通过代码或配置文件的方式进行配置）。以配置文件为例：

   ```xml
   <datawriter_qos name="demo" base_name="BuiltinQosLib::Generic.BestEffort">
   	...
   	<publish_mode>
   		<kind>ASYNCHRONOUS_PUBLISH_MODE_QOS</kind>
   	</publish_mode>
   	...
   </datawriter_qos>
   ```



## Security

DDS Security协议为DDS核心协议之一，为DDS提供能安全方面的支持，其主要功能包括身份认证，权限控制，加密，事件记录和数据标签。针对一般的DDS产品，使用Security功能需要执行以下几个步骤的操作：

1. 编写IdentityCa和PermissionCa的配置文件，并生成各自的证书
   1. IdentityCa：用于对Part.conf进行签名
   2. PermissionCa：用于对Governance和Permission配置文件进行签名
2. 编写用于配置Participant基本信息的Part.conf，并使用IdentityCa对其进行签名，获取Part证书和密钥
3. 编写配置文件Governance.xml和Permissions.xml
   1. Governance.xml：定义一系列保护规则
   2. Permissions.xml：定义谁可以适用这套保护规则
4. 使用PermissionCa对Governance.xml和Permissions.xml进行数字签名，获取签名后的文件PermissionCa.p7s和Permissions.p7s
5. 将下列生成的文件传入DDS配置文件，使之生效
   1. IdentityCa证书
   2. PermissionCa证书
   3. Part证书
   4. Part密钥
   5. PermissionCa.p7s
   6. Permissions.p7s

![image-20240905142625998](/home/majia/bst_repo/dal/doc/images/security_01.png)

Dal针对上述步骤提供了解决方案。

### 包安装

以1.4.2.0版本为例，在ADAS域安装包`bst-hanhai-dal-securiy_1.4.2.0-r0_aarch64.bpk`

### 证书生成工具

进入目录（TODO）

#### 功能

`dal-security-gen`提供5种功能：

1. `gen_root_ca`：生成根证书和密钥
2. `gen_part_ca`：生成Part证书和密钥
3. `gen_xml`：生成Governance.xml和Permissions.xml
4. `sign_xml`：对Governance.xml和Permissions.xml进行数字签名
5. `gen_all`：一键生成功能（推荐）

每个功能均需要传入`--output`参数，指定工作目录。**强烈建议在一次完整的生成过程中，所有功能均传入同一个工作目录**。

##### gen_root_ca

功能描述：指定IdentityCa.cnf配置文件和PermissionsCa.cnf配置文件，生成根证书IdentityCaCert.pem及其密钥IdentityCaKey.pem，PermissionsCaCert.pem及其密钥PermissionsCaKey.pem


> ```shell
> python3 dal_security_gen.py gen_root_ca --id_ca_cnf {IdentityCa.cnf路径} --perm_ca_cnf {PermissionsCa.cnf路径} --output {工作目录}
> ```

其中：

- IdentityCa.cnf：IdentityCa的配置文件，可参考TODO/resource/IdentityCa.cnf进行修改
- PermissionsCa.cnf：PermissionsCa的配置文件，可参考TODO/resource/PermissionsCa.cnf进行修改

执行成功后，将生成目录和文件：

```
${工作目录}
├── fastdds
│   ├── IdentityCaCert.pem
│   ├── IdentityCaKey.pem
│   ├── PermissionsCaCert.pem
│   └── PermissionsCaKey.pem
├── cyclonedds
│   ├── IdentityCaCert.pem
│   ├── IdentityCaKey.pem
│   ├── PermissionsCaCert.pem
│   └── PermissionsCaKey.pem
└── rticonnextdds
    ├── IdentityCaCert.pem
    ├── IdentityCaKey.pem
    ├── PermissionsCaCert.pem
    └── PermissionsCaKey.pem
```

##### gen_part_ca

功能描述：指定存放根证书IdentityCa的路径，IdentityCa配置文件路径，以及Participant的配置文件Part.cnf，生成证书PartCert.pem和密钥PartKey.pem


> ```shell
> python3 dal_security_gen.py gen_part_ca --part_cnf {Part.cnf路径} --id_ca_cert_path {IdentityCa证书的路径} --id_ca_conf_path {IdentityCa.cnf路径} --output {工作目录}
> ```

其中：

- IdentityCa.cnf：IdentityCa的配置文件，可参考TODO/resource/IdentityCa.cnf进行修改。需要和gen_root_ca功能传入的文件一致

- IdentityCa证书的路径：指定为gen_root_ca的工作目录即可，其中需要包含

  ```
  ${工作目录}
  ├── fastdds
  │   ├── IdentityCaCert.pem
  │   ├── IdentityCaKey.pem
  ├── cyclonedds
  │   ├── IdentityCaCert.pem
  │   ├── IdentityCaKey.pem
  └── rticonnextdds
      ├── IdentityCaCert.pem
      └── IdentityCaKey.pem
  ```

- Part.cnf：Participant在Security中的基本信息，可参考TODO/resource/part.cnf进行修改

执行成功后，将生成目录和文件：

```
${工作目录}
├── fastdds
│   ├── PartCert.pem
│   └── PartKey.pem
├── cyclonedds
│   ├── PartCert.pem
│   └── PartKey.pem
└── rticonnextdds
    ├── PartCert.pem
    └── PartKey.pem
```

##### gen_xmls

功能描述：指定domain_id和topics，生成Governance.xml和Permissions.xml



> ```shell
> python3 dal_security_gen.py gen_xmls --domain_id {domain_id} --topics {topicA} {topicB} ... --output ${工作目录}
> ```

其中

- domain_id：需要使用Security功能进行保护的domain id。可以配置为以下3种形式：
  - 固定id：--domain_id 20
  - 范围id：--domain_id 20-25
  - 所有id：--domain_id *
- topics：需要使用Security功能进行保护Topic。可以配置单个或多个Topic，如果配置多个Topic，用空格隔开即可
  - Topic名可使用局部通配符：--topics Plane Hel*
  - 可对所有Topic进行保护：--topics *

执行成功后，将生成目录和文件：

```
${工作目录}
├── fastdds
│   ├── Governance.xml
│   └── Permissions.xml
├── cyclonedds
│   ├── Governance.xml
│   └── Permissions.xml
└── rticonnextdds
    ├── Governance.xml
    └── Permissions.xml
```

##### sign_xmls

功能描述：指定根证书PermissionsCaCert.pem及其密钥PermissionsCaKey.pem的存放目录，以及配置文件Governance.xml和Permissions.xml的存放目录，对Governance和Permissions进行签名，生成签名后的Governance.p7s和Permissions.p7s文件



> ```shell
> python3 dal_security_gen.py sign_xmls --perm_ca_cert_dir {perm证书的路径} --xmls_dir {xml配置文件的路径} --output {工作目录}
> ```

其中

- perm证书的路径：需包含通过gen_part_ca生成的PermissionCa的证书和密钥

  ```
  ${perm证书的路径}
  ├── fastdds
  │   ├── PermissionsCaCert.pem
  │   └── PermissionsCaKey.pem
  ├── cyclonedds
  │   ├── PermissionsCaCert.pem
  │   └── PermissionsCaKey.pem
  └── rticonnextdds
      ├── PermissionsCaCert.pem
      └── PermissionsCaKey.pem
  ```

- xml配置文件的路径：需包含通过gen_xmls生成的xml文件

  ```
  ${xml配置文件的路径}
  ├── fastdds
  │   ├── Governance.xml
  │   └── Permissions.xml
  ├── cyclonedds
  │   ├── Governance.xml
  │   └── Permissions.xml
  └── rticonnextdds
      ├── Governance.xml
      └── Permissions.xml
  ```

执行成功后，将生成目录和文件：

```
${工作目录}
├── fastdds
│   ├── Governance.p7s
│   └── Permissions.p7s
├── cyclonedds
│   ├── Governance.p7s
│   └── Permissions.p7s
└── rticonnextdds
    ├── Governance.p7s
    └── Permissions.p7s
```

##### gen_all

功能描述：一键生成功能，将上述4种功能结合在一起，提供更加便捷的证书生成过程。



> ```shell
> python3 dal_security_gen.py gen_all --domain_id {domain_id} --topics {topicA} ${topicB} ... --output {工作目录}
> ```

IdentityCa.cnf和PermissionsCa.cnf使用默认文件：TODO/resource/IdentityCa.cnf和TODO/resource/PermissionsCa.cnf

Part.cnf使用默认文件：TODO/resource/Part.cnf

执行成功后，将生成目录和文件：

```
${工作目录}
├── fastdds
│   ├── IdentityCaCert.pem
│   ├── IdentityCaKey.pem
│   ├── PermissionsCaCert.pem
│   ├── PermissionsCaKey.pem
│   ├── PartCert.pem
│   ├── PartKey.pem
│   ├── Governance.xml
│   ├── Permissions.xml
│   ├── Governance.p7s
│   └── Permissions.p7s
├── cyclonedds
│   ├── IdentityCaCert.pem
│   ├── IdentityCaKey.pem
│   ├── PermissionsCaCert.pem
│   ├── PermissionsCaKey.pem
│   ├── PartCert.pem
│   ├── PartKey.pem
│   ├── Governance.xml
│   ├── Permissions.xml
│   ├── Governance.p7s
│   └── Permissions.p7s
└── rticonnextdds
    ├── IdentityCaCert.pem
    ├── IdentityCaKey.pem
    ├── PermissionsCaCert.pem
    ├── PermissionsCaKey.pem
    ├── PartCert.pem
    ├── PartKey.pem
    ├── Governance.xml
    ├── Permissions.xml
    ├── Governance.p7s
    └── Permissions.p7s
```


#### 帮助

针对dal-security-gen脚本，可使用`-h`参数查询功能：

> ```
> python3 dal_security_gen.py -h
> ```

针对各个功能，可使用`-h`参数查询每个功能详细使用方法，以gen_root_ca为例：

>```
>python3 dal_security_gen.py gen_root_ca -h
>```

### 如何在Dal中使用

#### dal_fastdds

在dal_fastdds中使用，需要遵循以下步骤：

1. 使用`证书生成工具`生成证书

2. 编写dal_fastdds的QoS配置文件（参考“配置文件”章节），在需要应用Security的DomainParticipant的配置中传入证书。比如生成的证书保存在`/userdata`目录，并且创建`profile_name`为`MyDomainParticipant`的Domainparticipant，则参考如下：

   ```xml
   ...
   <participant profile_name="MyDomainParticipant">
       <rtps>
           <propertiesPolicy>
               <properties>
                   <property>
                       <name>dds.sec.auth.plugin</name>
                       <value>builtin.PKI-DH</value>
                   </property>
                   <property>
                       <name>dds.sec.auth.builtin.PKI-DH.identity_ca</name>
                       <value>file:///userdata/fastdds/IdentityCaCert.pem</value>
                   </property>
                   <property>
                       <name>dds.sec.auth.builtin.PKI-DH.identity_certificate</name>
                       <value>file:///userdata/fastdds/PermissionsCaCert.pem</value>
                   </property>
                   <property>
                       <name>dds.sec.auth.builtin.PKI-DH.private_key</name>
                       <value>file:///userdata/fastdds/PartKey.pem</value>
                   </property>
                   <property>
                       <name>dds.sec.access.plugin</name>
                       <value>builtin.Access-Permissions</value>
                   </property>
                   <property>
                       <name>dds.sec.access.builtin.Access-Permissions.permissions_ca</name>
                       <value>file:///userdata/fastdds/PermissionsCaCert.pem</value>
                   </property>
                   <property>
                       <name>dds.sec.access.builtin.Access-Permissions.governance</name>
                       <value>file:///userdata/fastdds/Governance.p7s</value>
                   </property>
                   <property>
                       <name>dds.sec.access.builtin.Access-Permissions.permissions</name>
                       <value>file:///userdata/fastdds/Permissions.p7s</value>
                   </property>
                   <property>
                       <name>dds.sec.crypto.plugin</name>
                       <value>builtin.AES-GCM-GMAC</value>
                   </property>                
                   <property>                                                               
                       <name>rtps.participant.rtps_protection_kind</name>
                       <value>ENCRYPT</value>
                   </property>
               </properties>
           </propertiesPolicy>
       </rtps>
   </participant>
   ...
   ```

3. 使用`dal_create_domain_participant_with_profile`接口创建Domainparticipant，并且`profile_name`需要和QoS配置文件中指定的profile_name相同

4. 环境变量`DAL_CONFIG_PATH`指定为QoS配置文件的路径，运行程序。

#### dal_cyclonedds

在dal_cyclonedds中使用，需要遵循以下步骤：

1. 使用`证书生成工具`生成证书

2. 编写dal_cyclonedds的QoS配置文件（参考“配置文件”章节），在需要应用Security的DomainParticipant的配置中传入证书。比如生成的证书保存在`/userdata`目录，则配置文件参考如下。注意，cyclonedds的配置文件不支持针对某个DomainParticipant生效，而是通过指定domain_id对整个domain生效。

   ```xml
   <?xml version="1.0" encoding="UTF-8" ?>
   <CycloneDDS xmlns="https://cdds.io/config" 
   xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" 
   xsi:schemaLocation="https://cdds.io/config https://raw.githubusercontent.com/eclipse-cyclonedds/cyclonedds/master/etc/cyclonedds.xsd">
       <Domain Id="any">
           <Security>
             <Authentication>
               <Library initFunction="init_authentication" finalizeFunction="finalize_authentication" path="dds_security_auth"/>
               <IdentityCA>file:/userdata/fastdds/IdentityCaCert.pem</IdentityCA>
               <IdentityCertificate>file:/userdata/fastdds/PartCert.pem</IdentityCertificate>
               <PrivateKey>file:/userdata/fastdds/PartKey.pem</PrivateKey>
             </Authentication>
             <Cryptographic>
               <Library initFunction="init_crypto" finalizeFunction="finalize_crypto" path="dds_security_crypto"/>
             </Cryptographic>
             <AccessControl>
               <Library initFunction="init_access_control" finalizeFunction="finalize_access_control" path="dds_security_ac"/>
               <PermissionsCA>file:/userdata/fastdds/PermissionsCaCert.pem</PermissionsCA>
               <Governance>file:/userdata/fastdds/Governance.p7s</Governance>
               <Permissions>file:/userdata/fastdds/Permissions.p7s</Permissions>
             </AccessControl>
           </Security>
       </Domain>
   </CycloneDDS>
   ```

3. 环境变量`DAL_CONFIG_PATH`指定为QoS配置文件的路径，运行程序。

#### dal_rticonnextdds

在dal_rticonnextdds中使用，需要遵循以下步骤：

1. 使用`证书生成工具`生成证书

2. 编写dal_rticonnextdds的QoS配置文件（参考“配置文件”章节），在需要应用Security的DomainParticipant的配置中传入证书。比如生成的证书保存在`/userdata`目录，并且创建`profile_name`为`MyDomainParticipant`的Domainparticipant，则参考如下：

   ```xml
   ...
   <qos_profile name="MyDomainParticipant" base_name="BuiltinQosLib::Generic.Security" is_default_qos="true">
       <domain_participant_qos>
           <participant_name>
               <name>dal_testcase_participant_talker</name>
           </participant_name>
           <property>
               <value>
                   <!-- Certificate Authorities -->
                   <element>
                       <name>dds.sec.auth.identity_ca</name>
                       <value>file:/userdata/fastdds/IdentityCaCert.pem</value>
                   </element>
                   <element>
                       <name>dds.sec.access.permissions_ca</name>
                       <value>file:/userdata/fastdds/PermissionsCaCert.pem</value>
                   </element>
                   <!-- Participant Public Certificate and Private Key -->
                   <element>
                       <name>dds.sec.auth.identity_certificate</name>
                       <value>file:/userdata/fastdds/PartCert.pem</value>
                   </element>
                   <element>
                       <name>dds.sec.auth.private_key</name>
                       <value>file:/userdata/fastdds/PartKey.pem</value>
                   </element>
                   <!-- Signed Governance and Permissions files -->
                   <element>
                       <name>dds.sec.access.governance</name>
                       <value>file:/userdata/fastdds/Governance.p7s</value>
                   </element>
                   <element>
                       <name>dds.sec.access.permissions</name>
                       <value>file:/userdata/fastdds/Permissions.p7s</value>
                   </element>
               </value>
           </property>
       </domain_participant_qos>
   </qos_profile>
   ...
   ```

3. 使用`dal_create_domain_participant_with_profile`接口创建Domainparticipant，并且`profile_name`需要和QoS配置文件中指定的profile_name相同

4. 环境变量`DAL_CONFIG_PATH`指定为QoS配置文件的路径，运行程序。

## 可能遇到的问题

1. 使用代码生成python脚本时，找不到`em`模块

   使用pip安装`em`模块：

   ```shell
   pip3 install empy==3.3.4
   ```

2. 使用代码生成python脚本时，找不到`lark`模块

   使用pip安装`lark`模块：

   ```shell
   pip3 install lark
   ```
