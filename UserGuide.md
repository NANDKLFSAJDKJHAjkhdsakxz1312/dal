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
├── dal_msg_gen              # 自定义消息类型工具包，基于用户提供的idl文件，生成头文件和动态库
├── TestCases                # 简单的发布订阅通信case
└── CMakeLists.txt
```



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



## 自定义消息类型

### idl文件定义

> 1. 本方案中，用package的方式管理具有相关性的一类消息类型，即相关联的一系列消息类型可以定义在同一个package内。生成代码后打包共享库的粒度也是package，这样可以减少生成共享库的数量。
>
> 1. package和消息类型名之间还增加了命名空间`msg`，这样做是为“请求/响应”消息类型定义预留空间。用以区分“发布订阅”和“请求/响应”两种不同类型的消息类型定义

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



### 代码生成工具

dal提供代码生成工具，将用户定义的idl文件生成应用程序所需头文件和共享库。

1. 在项目路径中进入

```shell
cd dal_msg_gen
```



2. 执行python脚本，生成代码

- 参数1：main.py，代码生成的python脚本
- 参数2：用户存放消息类型package的路径

```shell
// ${dir}为用户存放消息类型package的路径
python3 main.py ${dir}/my_package
```



3. 如果执行成功，将会看到生成头文件和共享库

   1. 头文件

      生成路径：`${dal项目路径}/dal_msg_fen/build/{package名}/dalidl_generator_cpp`

      一个package中定义的所有idl,都存放在以package命名的路径下：

      ![image-20230810173433605](./doc/images/gen_header.png)

      使用方式：用户将以package名的目录拷贝到自己的项目路径下，在cmake中包含目录即可

   2. 共享库

      生成路径：`${dal项目路径}/dal_msg_fen/build/{package名}/build`

      共享库包含3个：

      ```
      lib${package名}__dalidl_typesupport_cpp.so
      lib${package名}__dalidl_typesupport_fastrtps_cpp.so
      lib${package名}__dalidl_typesupport_introspection_cpp.so
      ```

      ![image-20230810173004362](./doc/images/gen_lib.png)

      使用方式：用户将生成的共享库拷贝到应用程序同一目录，或者拷贝到/usr/lib下即可

   

4. 用户使用

   如果用户希望使用此消息类型，只需在cmake文件中包含头文件目录，并将生成的共享库拷贝到应用程序同一目录，或者拷贝到/usr/lib下即可。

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



## pubsub用例

程序目录位于：`/usr/bin/dal/TestCases/Helloworld`

源码目录位于：`${dal项目路径}/TestCases/HelloWorld`

测试程序使用的消息类型的头文件的目录在：`${dal项目路径}/TestCases/HelloWorld/dalidl_generator_cpp`

![image-20230810175454462](./doc/images/testcase.png)

### talker

测试程序使用方式：

```shell
// size: 默认消息对象AllAtype中可变数组包含的字节数目，可用于控制发送msg的size大小
// freq：发送频率，单位为Hz
./hmw_testcase_talker size freq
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
./hmw_testcase_listener
```



源码（仅分析创建datareader的过程）

```c++
...
// 创建datareader的listener callbacks对象，并初始化为0。
dal_datareader_listener_callbacks_t reader_callbacks = {0};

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

当前目录下的dal实现层共享库 > /usr/lib/dal实现层共享库。比如用户如果指定`DAL_IMPLEMENTATION=cyclonedds`，且在`/userdata/user`下执行`dal_testcase_listener`程序，则有限会查找`/userdata/user`是否存在`libdal_cyclonedds.so`共享库，没有的话再去查找`/usr/lib`下是否有此共享库。如果都没找到，进程将会直接结束。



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

![image-20230816181707988](./doc/images/rti_install_01.png)

选择安装路径：

![image-20230816181727922](./doc/images/rti_install_02.png)

![image-20230816181903643](./doc/images/rti_install_03.png)

安装完成后，安装路径中的目录结构如图

![image-20230816181935397](./doc/images/rti_install_04.png)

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

![image-20230817094013426](./doc/images/rti_01.png)

填写此表单，就会将licence发到邮箱里：

![](./doc/images/rti_02.png)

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

1. [api mode] 通过dal_load_config_from_path函数，指定配置文件路径
2. [env mode] 通过环境变量DAL_CONFIG_PATH，指定配置文件方式
3. [code mode] 代码中设置QoS策略对象，传入创建entity的函数，设置QoS

优先级为1 > 2 > 3。如果优先级高的方式生效，则优先级较低的方式就不会生效。

具体流程如图所示：

![image-20230811165931148](./doc/images/conf.png)



### 推荐使用方式

推荐在代码中设置QoS策略，以保证在使用不同DDS实现的情况下的QoS策略的统一性。如果需要临时修改QoS，则可编写配置文件，通过环境变量或者api的方式进行加载。

### 配置文件模板

在dal的TestCases用例中，针对每种支持的DDS，提供了可使用的配置文件，用户可在此基础上进行修改后进行使用。路径位于：`${dal项目路径}/TestCases/HelloWorld/conf`。

注意：用户不应修改配置文件中各个entity（如participant，datawriter等）标签中的profile_name，只需修改标签内的QoS策略即可：

fastdds配置文件：

![image-20230811142542777](./doc/images/fastdds_xml.png)

rticonnextdds配置文件：

![image-20230811142855606](./doc/images/rti_xml.png)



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



## 可能遇到的问题

1. 使用代码生成python脚本时，找不到`em`模块

   使用pip安装`em`模块：

   ```shell
   pip3 install empy
   ```

2. 使用代码生成python脚本时，找不到`lark`模块

   使用pip安装`lark`模块：

   ```shell
   pip3 install lark
   ```



## 接口文档

http://bstcd.stuffs.biz/auto-platform/bst-autoplatform/documents/blob/jia.ma/zh-hans/BST-platform-SDK-API-reference-manual/dal.md
