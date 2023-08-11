# dds抽象层开发计划和进度管理

## 开发计划

| 时间               | 计划                                                         |
| ------------------ | ------------------------------------------------------------ |
| ? ~ 2023/2/1       | 开展技术讨论，拟定dds抽象层软件架构，消息类型统一方案等技术点 |
| 2023/2/2~2023/2/28 | 完成第一版api和ds设计，完成hmw_fastdds的开发，覆盖cyberRT中依赖dds的所有场景 |
| 2023/3/1~2023/3/17 | 完成cyberRT中对dds的依赖从fastdds切换到dds抽象层的切换工作   |
| ？                 |                                                              |
| ？                 |                                                              |
| ？                 |                                                              |

## 第一个迭代版本开发计划

1. 设计dds抽象层接口和数据结构
2. 基于简单的消息类型，手动编写【消息类型抽象类】的接口和实现，fastdds消息适配层，cyclonedds(C）消息适配层，辅助前期开发
3. 搭建编译框架和软件框架，实现对dds实现层的动态加载（已完成）
4. 设计Entity的事件的统一管理管理机制，提供对外暴露的接口
5. 开发dds_impl_fastdds实现层代码，调通dds基本通信
6. 开发dds_impl_cyclonedds实现层代码，调通dds基本通信
7. 开发代码生成器，基于idl生成消息类型抽象类的h和src文件，生成fastdds消息适配层和cyclonedds_C消息适配层
8. 将dds抽象层替换cyber中原有的fastdds依赖

## 进度

### ? ~ 2023/2/1  

开展技术讨论，拟定dds抽象层软件架构，消息类型统一方案等技术点

### 2023/2/2~2023/2/6

设计抽象层Entity创建销毁的api，Entity数据结构。跑通简单的基于fastdds的HelloWorldDemo

### 2023/2/8~2023/2/10

近期计划

1. 阅读dds_v1.4规范，梳理其中哪些API和数据结构需要抽象，形成API的h文件（第一个版本尽量简单，满足cyber对dds的所有依赖即可）
2. 将dds规范中所有DS和API整理成表，记录当前已经抽象的部分（TODO）
3. 完成qos，status，listener的抽象（condition，waitset的抽象）



细节：

1. 讨论qos，status，condition，waitset，listener的抽象方式
2. 罗刚：完成qos，status的抽象
3. 马嘉：完成listener的抽象



本周已完成

1. 基于dds规格，将全量数据结构和api进行抽象，遗留部分见base_types.h的TODO
2. example_Helloworld用例中，entity创建已编译通过
3. seq已编码完成，已提交



### 2023/2/13~2023/2/17

本周计划

1. 在跑通基于fastdds的HelloWorld的基础上，基于抽象的API和数据结构，继续开发fastdds实现层。范围为cyberRT依赖的内容
   1. 马嘉：pub，datawriter
   2. 罗刚：sub，datareader



细节

1. 各个Entity的Qos在c中如何表示默认值（已解决，用宏表示NULL）
2. hmw_qos向fastdds_qos的转换（等待hmw中string表示完成后，再编码）
3. hmw_listener向fastdds的listener的转换
4. EntityQoS都是通过struct表示，
   1. 字段为struct*：需要手动分配/释放内存，操作复杂
   2. 字段为struct：使用前 初始化为0；使用时，如何判断**是没用到某个QoSPolicy，还是QoS的值为0**
      1. 加flag：判断某项qos是否设置。通过set_xxxQoS_enable使能此项设置
5. qos默认策略目前通过create_xxx_qos中写死，考虑使用表驱动或文件加载？



本周已完成

1. qos的默认值，自定义
2. listener框架搭建，还剩余设置listener中的callback
3. statusmask提供默认值
4. qos自定义中由于数据结构StringSeq还未定义，还剩余一些qospolicy需补充



### 2023/2/20~2023/2/24

本周计划

1. Listener，Topic，TypeSupport
2. read，write
3. 测试用例
4. 基本类型Seq，stringSeq



细节

1. status从fastdds到hmw的转换（done）

2. fastdds实现层中，类型转换使用c++方式（done）

3. InstanceHandle_t转换存在大小端问题（TODO）

4. converter抽象为类（done）

5. 弱化topicdescription的概念，只使用topic（done）

6. 不要用long long，用u32（done）

7. 安全问题（done）

   ![image-20230223182114568](.\images/problem_01.png)

8. 内存安全问题

   1. fastdds中，析构entity的同时，会不会同时析构其绑定的listener。如果事先手动析构了listener，enetity析构时会不会出错？（使用refcount保证删除顺序）



### 2023/2/27~2023/2/28

1. 解决封装修改后的编译问题，将HmwEntityImpl拆分大文件，h文件（done）
2. Entity依赖converter，converter依赖两个数据结构（done）
3. 合适的命名，严格的代码规范检查
4. Listener的引用计数应该在entity真正创建时绑定listener和entity被销毁时，增减(不修改)
5. Allocator的模板，参数可以不带前缀后缀（done）
6. 清理未包含的h文件（需要借助静态检查）
7. 智能指针改造(做不到，因为void*不能接收智能指针)
9. 类型强转改造
   1. 删掉delete的括号（done）
   2. 删掉reinterpret_cast的括号（done）



### 2023/3/1~2023/3/3 2023/3/6~2023/3/10 

#### week1

1. 分析拆分后的cyber，哪些部分对dds有依赖

   | name              | 是否依赖dds                                                  |
   | ----------------- | ------------------------------------------------------------ |
   | cyberrt-infra     | no                                                           |
   | cyberrt-tools     | 依赖动态库fastrtps，fastcdr（因为依赖cyber，而cyber依赖这两个库），不直接依赖源码 |
   | cyberrt-scheduler | no                                                           |
   | adsp-com          | yes                                                          |

2. 分析adsp-com中对fastdds的依赖（先关注1即可）

   1. ./cyber：可替换dds抽象层
   2. ./env_check_tools/fastrtps_HelloWorld：基于fastdds的HelloWorld用例（fastrtps风格），是否保留？
   3. ./examples/DDS_Security_Unittest/HelloWorldxxx：又保存了一份基于fastdds的HelloWorld用例（fastdds风格），是否保留？
   4. ./examples/DDS_Security_Unittest/certs：
   5. ./examples/DDS_Security_Unittest/certs/certs：
   6. ./examples/GenerateX509CA：
   7. ./examples/SecureHelloWorldExample：基于fastdds的HelloWorld用例（fastrtps风格） + certs
   8. ./TestCases/certs：
   9. ./TestCases/HelloWorldExample：基于fastdds的HelloWorld用例（fastdds风格）
   10. ./TestCases/SecureHelloWorldExample：基于fastdds的HelloWorld用例（fastdds风格）
   11. ./TestCases/SecureHelloWorldExample/certs
   12. ./TestCases/SecureHelloWorldExample/conf

3. 梳理cyber中有哪些依赖，dds抽象层还未覆盖

   | 模块                  | 类型                                                         |
   | --------------------- | ------------------------------------------------------------ |
   | topology_manager      | eprosima::fastrtps::rtps::ParticipantDiscoverypnfo           |
   | topology_manager      | eprosima::fastrtps::rtps::GUID_t                             |
   | participant_listener  | 回调函数：on_participant_discovery，                                               数据结构：eprosima::fastrtps::rtps::ParticipantDiscoveryInfo |
   | participant_listener  | ParticipantAttributes                                        |
   | attributes_filler     | eprosima::fastrtps::rtps::qos策略  eprosima::fastrtps::qos策略 |
   | participant           | domainPartQos的qos策略                                       |
   | participant           | eprosima::fastdds::rtps::UDPv4TransportDescriptor            |
   | participant           | eprosima::fastrtps::rtps::Locator_t                          |
   | rtps_test             | 包含很多rtps层的qos                                          |
   | underlay_message_type | 由fastdds的idl生成，依赖fastcdr                              |
   | underlay_message      | 由fastdds的idl生成，依赖fastcdr                              |
   | rtps_transmitter      | eprosima::fastrtps::rtps::WriteParams                        |

   - qos策略，见《cyber使用到的fastdds接口梳理》

   - ParticipantDiscoveryinfo：rtps层，PDP，调研其他dds是否暴露类似数据结构

     - 雨燕dds：有，RemoteParticipantInfo

     - cyclonedds文档中没发现，源码量大
       1. 尝试通过gdb发现SPDP过程（No）
       2. github上体issus给cyclonedds
          1. 创建reader监听DDS_BUILTIN_TOPIC_DCPSPARTICIPANT，能拿到participant上线消息，但下线拿不到
          2. 继续问

   - ParticipantAttributes如果没用就去掉头文件包含（done）

   - 第一轮讨论结果：

     ![image-20230302103901061](./images/func_beside_dds.png)

4. cyberRT的fastdds替换（done）

   1. hmw添加make install
   
   2. manager
   
   3. participant
   
   4. rtps_transmitter
   
   5. rtps_dispatcher
   
   6. topologymanager
   
   7. （难点）dds抽象层中的listener的回调函数如何访问到外界？（done）
   
      1. fastdds中，c++下，用户可以自行继承Listener，重写后的on_xxx_callback也能访问到Listener的对象
      2. hmw提供的c风格callback，无法访问到除callback入参之外的资源
      3. 解决方式：hmw的callback提供void\*，on_xxx_callback传入这个 void\*，为callback提供访问外部资源的能力
   



#### week2

1. 3.6这一周：先把不包含以下3个功能的cyber编译并调试通过（done）

   1. 无participantListener的监测particiapnt（进程）异常下线功能（TODO）
   2. qos暂不支持fastdds特有的策略（TODO）
   3. RtpsTransmitter在write时，不带WriteParams（TODO）
   4. 不使用TopicManager（TODO）
   5. 屏蔽participant qos中节点隔离功能（TODO）

2. 解决ctrl+c时，无法delete_datareader_listener的问题：已解决：redmine32054（done）

3. 测试cyclonedds监测participant下线的方案（done）

   1. eboasson提供了listtopics的例程：cyclonedds/examples/listtopics/listtopics.c

   2. 启动例程后，再启动HelloworldPublisher：系开启topic discovery

       ![image-20230308170142497](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230308170142497.png)

   3. 根据eboasson建议，创建reader监听DDS_BUILTIN_TOPIC_DCPSPARTICIPANT的消息（done）

      1. info.valid_data==true：接收到正常sample
      2. info.instance_state == DDS_NOT_ALIVE_DISPOSED_INSTANCE_STATE：participant下线，对应内置topic的writer下线前dispose
      3. 代码传到hmw/cyclonedds

4. 设计监测participant下线的接口（TODO）

   想法：

   1. OnParticipantChange在任何dds实现中均作为participant上线/异常下线的回调函数
   2. OnParticipantChange传入struct，struct中包含① participant_name ② guid，保留①是为了兼容原生cyber

   TODO：
   研究guid中什么字段表示host，什么字段表示pid，什么字段表示同一个DomainParticipant下的entity



TODO：将hmw中的string_t修改为hmw_string_t



### 2023/3/13~2023/3/17 

participant_listener改造

1. 当前将participant_name的设置取消了，导致Topology_manager的participant的名称在fastdds中为默认“RTPSParticipant”

   暂不将participant_name恢复为host+ip，维持现状，先调通participant上下线时使用guid来维护拓扑的功能

2. 3个manager的OnTopoModuleLeave改造（done）

   1. 加参数
   2. 改造WareHouse的Search，Remove，

3. TopoModuleCacheProcess改造（done）

4. 测试（出现问题）

   1. 两台主机间未替换dds抽象层的TestCase不能互通（已解决，换新版本`ads-platform_version:V3.0.1-20230313`）
   2. 两主机间替换dds抽象层的TestCase不能互通（writeParam相关，分析见下）（done）
      1. 进程间改成rtps
         1. 配置相同domainid，服务发现reader能进回调，rtps层没问题（done）
         2. cyber中校验sender_id出错（**问题在这里**）
      2. 检查主机内/主机间的服务发现的reader有没有进on_data_available回调（有）
      3. locator未配置（不是这个原因）
   3. 修改后的cyber之间，服务发现（done）
      1. 上线（通过）
      2. 正常下线（通过）
      3. 异常下线（需要另一台A1000b，运行时拔掉网线，观察是否进入对应分支）（通过）
   5. 缓存
      1. TopoModuleCacheProcess是否进入正确分支
         1. 上线（通过）
         2. 正常下线（通过）
         3. 异常下线（通过）
   5. 与切换dds抽线曾的cyber之间，服务发现（不能进入participant_discovery的回调，Qos配置？或者其他？）
      1. 上线（不通过）
      2. 正常下线（不通过）
      3. 异常下线
      4. 排查手段：
         1. 用库上版本，一个不做改动，一个设置participant的qos为默认，看能否进入OnParticipantChange回调（不能）



#### WriteParam导致切换dds抽象层之后，cyber不能互通的原因分析

##### rtps发送时

1. `Transmitter<M>Transmitter`构造器中，设置`msg_info_`字段
   1. `sender_id_`设置为Transmitter的父类Endpoint的属性：`Identity id_`
      1. `Identity`的无参构造：
         1. `char[8] data_`：随机生成
         2. `hash_value_`：将`data_`作为string，取hash
         3. `hash_value_str_`：将`hash_value_`作为string
   2. `seq_num_`设置为Transmitter的属性`seq_num_`，每次`Transmit`时，调用`NextSeqNum`将`seq_num_`递增
2. `RtpsTransmitter<M>::Transmit`传输时，携带了`WriteParams`，其`related_sample_identity`字段中两个字段都被设置
   1. `writer_guid_`：前8字节填充`msg_info_.sender_id`，后8字节填充`msg_info_.spare_id`
   2. `sequence_number_`：填充`msg_info_.msg_seq`，high和low分别表示32bit，共64bit

##### **rtps接收时**

1. 数据收发的`reader`均会绑定`sub_listener`，`sub_listener`定义了`on_data_available_callback`，rtps层接收到数据即触发
   1. fastdds中，`API: datareader_take_next_sample`接收的SampleInfo除了包含dds规定的SampleInfo，还额外包含`related_sample_identity`
      1. 提取`related_sample_identity.writer_guid_`，前8字节放到`sender_id`，后8字节放到`spare_id`
      2. 提取`related_sample_identity.seq_num_`
      3. 将sender_id，spare_id，seq_num_放进`MessageInfo`
2. 调用绑定的回调函数，执行`RtpsDispatcher::OnMessage`
   1. RtpsReceiver初始化时
      1. `msg_listeners_`：当`RtpsReceiver`初始化时，将**处理接收的函数**对象放在ListenerHandler中，而`[channel_id:handler]`以kv对的形式放在这里
      2. `ListenerHandler`中的`signals_[oppo_id]`存放真正的**处理接收的函数**，在ListenerHandler::Connect时设置
   2. 执行`RtpsDispatcher::OnMessage`
      1. 基于`channel_id`拿到`handler`，调用`ListenerHandler::Run`
      2. 从`MessageInfo`中提取`sender_id`，即writer的`rtps_tranmsitter`的`sender_id_`，以此为key从`signals_`中寻找
   3. `Transport::Instance()->CreateReceiver`时，**处理接收的函数**中获取`MessageInfo`中的`seq_num`，以此作为包序号

##### **图示**

![image-20230315104724321](./images/sender_id2.png)

##### **代码**

![image-20230315104640633](./images/sender_id.png)

##### 解决方案

目标：

1. 切换dds抽象层的cyber与未切换的cyber兼容
2. fastdds之外的其他dds兼容



20230315讨论：

1. 必须在cyber中识别用了哪个dds（done）

   1. 增加通过环境变量识别dds_type的功能
   2. fastdds：需要带WriteParams
   3. 非fastdds：只能调用write(void *)

2. 在fastdds实现层增加对WriteParams的支持（done）

   1. 增加writeparams数据结构
   2. hmw实现层增加带writeparams的api，hmw_fastdds实现此api

3. 测试在idl加字段前后，是否能互通（done。结论：可以互通）

   1. 如果能互通，就可以在underlaymessage中加字段。①保证新旧cyber互通，②保证所有dds格式统一

   2. 如果不能互通？

   3. 测试结论：可以互通

      1. > 测试用例：
         >
         > ~/fastdds/workspace_DDSHelloWorld/                  # 2字段
         >
         > ~/fastdds/workspace_DDSHelloWorld_idl_modified      # 4字段

      2. 要求

         1. 无论idl是否一致，pub和sub的topic_name和type_name需要一致（需要在xxxPubSubTypes.cxx中修改）
         2. 多字段pub -> 少字段sub：OK
         3. 少字段pub -> 多字段sub：需要在xxx::deserialize()中将多余的字段try...catch

4. cyber的underlay_message中增加字段（done）

   1. fastdds增加此字段本身无用，依旧使用带writeParams的write，并从take_next_sampe中related_sample_identity获取信息。增加字段只是为了切换dds后underlay_message字段统一，为后续不同dds实现层互通做准备

5. 在cyber中write和read处增加对writeparams的支持（done）

   1. seq_num
   2. sender_id
   3. spare_id



#### 解决cyber的participant和默认qos配置的participant不能服务发现的问题

根因：qos配置不匹配

解决：实际上是解决如何设置dds规格之外的qos的问题

讨论结果：

1. 在hmw_domain_participant_qos_t中增加
   1. localhost
   2. multicast_group

2. 在cyber中增加目录，存放不同dds的配置文件（xml/json），hmw中增加接口，读取配置文件，设置对应的qos

   1. participant qos：rtps_transport_conf（TODO）

   2. 节点隔离（TODO）

      ```
      http://bstcd-nas-httpdir.bstai.top/Build_Version_Package/a1000-gcc-FAD-project-release-ADSP_release/v2.3.0.0-20230318/v2.3.0.0-20230318-0853/document_release/platform/%5BBST-platform-SDK-user-guide%5DBST-Platform-SDK%E7%94%A8%E6%88%B7%E6%8C%87%E5%8D%97.pdf
      
      《支持TransportConfigQos》
      《节点隔离》
      ```

   3. participant qos：flow_controller（TODO）

3. 针对fastdds的service/client功能，cyber判断如果使用fastdds，就执行init.cc中的配置；否则直接报错（节点隔离）



步骤

1. 看cyber中如何通过环境变量和配置文件，设置localhost和multicast_group（节点隔离）（done）
   1. localhost：true/false
   2. multicast_group：string[]（cyber_infra/cyber/proto/node_isolate.proto）
2. 在hmw中修改 hmw_xxx_qos_t，增加1中字段，在hmw_fastdds修改converter，写测试用例（done）
3. 在cyber中应用2中定义的新的hmw_xxx_qos_t（done）
4. 在cyber中判断dds类型，是fastdds才在init.cc中启用service/client功能（done）
   1. fastdds中仅提供了”环境变量“和API两种方式修改服务发现方式，不能混用。且未提供xml的方式
   2. 结论：沿用当前int.cc中用环境变量配置的方式，不作任何修改

5. 不同dds如何配置qos
   1. cyber/conf中增加dds文件夹，存放每个dds的qos配置文件（done）
   2. dds抽象层提供一个接口，功能为：获取本dds的qos配置文件的真实路径，设置到实现层中（done）
   3. 抽象层中对dds层的qos策略要优先于配置文件（done）
   4. 某些qos修改为配置文件来配置之后，涉及到文档修改的，需要修改对应的文档说明**（TODO）**
      1. cyber.pb.conf的rtps_transport_conf配置，挪到xml中
      2. participant的Unicast/Multicast，挪到xml中
      3. participant的whitecast，挪到xml中
   5. qos的细节（done）
      1. 2.6.1版本，flow_controller不能通过xml进行设置（done，新增一个单独配置流控的xml）
      2. cyber中，writer和reader的qos是通过RoleAttr中的QosProfile进行设置，如何兼容？（done，QosProfile中dds内的配置项会设置到hmw_writer/reader_qos，其他配置通过xml配置）
      3. writer用到flow_controller （done，加载flowcontrol.xml成功后，writer也会使能流控功能）
   6. qos
      1. hmw_fastdds中，通过xml设置participant，reader，writer的qos，已经测试通过（done）
      2. hmw_fastdds中，创建participant，reader，writer之前，ConvertQos之前，先通过xml加载配置的Qos（done）
      3. cyber中，paricipantQos的transport，从cyber.pb.conf切换到实现层：unicastLocator中配置了的IP，就放到实现层中（done）




结果：切换dds前后的CYBER可以互通了，原因是particpantQos的portBase和gain未配置



TODO

1. 在hmw中增加检查自己是什么dds实现的接口（done）

2. 节点隔离中使用到了日志功能

3. 分类：哪些dds规格之外的qos，其他dds也有，那些没有，分类讨论（done）

   ```
   domainPartQos
   ├── wire_protocol
   │   ├── port
   │   │   ├── domainIDGain (conf)
   │   │   └── portBase (conf)
   │   └── builtin
   │       └── discovery_config
   │           ├── discoveryProtocol
   │           ├── use_SIMPLE_EndpointDiscoveryProtocol
   │           ├── m_simpleEDP
   │           │   ├── use_PublicationReaderANDSubscriptionWriter
   │           │   └── use_PublicationWriterANDSubscriptionReader
   │           ├── leaseDuration
   │           │   └── seconds
   │           └── leaseDuration_announcementperiod
   │               └── seconds
   ├── transport (conf)
   │   ├── use_builtin_transports
   │   ├── send_socket_buffer_size
   │   ├── listen_socket_buffer_size
   │   └── user_transports
   │       ├── Add UDPv4TransportDescriptor
   │       │   ├── interfaceWhiteList
   │       │   ├── maxMessageSize
   │       │   └── maxInitialPeersRange
   │       └── Add SharedMemTransportDescriptor
   └── flow_controllers (conf)
       └── Add FlowControllerDescriptor
           ├── name
           ├── scheduler
           ├── max_bytes_per_period
           └── period_ms
   ```

4. hmw项目在CI服务器上编译通过（done）

   > // 编译命令
   >
   > xiyan.dong@44:/data2/xiyan.dong/linux/bstos/meta-ads-platform/recipes-middleware/hmw$ bitbake hmw
   >
   > // 编译结果
   >
   > xiyan.dong@44:/data2/xiyan.dong/linux/bstos/build/tmp/work/aarch64-bst-linux/hmw/1.0-r0/build/hmw

5. 修改hmw的make install，可以安装lib/bin/include（done）

6. cyberRT中TopicManager也切换成抽象层（done，且重构了TopicManager，简化）

7. 调研切换抽象层对service/client的影响，以及其他TestCases的影响

   1. test_service（通过）

   2. test_service_server + test_service_client（通过）

8. 调研切换抽象层对tools的影响

   1. cyber_recorder / cyber_monitor，测试通过（编译recorder/monitor时需要更新cyber和cyber_infra的h文件）

   2. cyber/tools

      1. cyber_service

      ![image-20230329134921427](./images/cyber_service.png)

      2. cyber_node

      ![image-20230329135006631](./images/cyber_node.png)

      3. 如上图，cyber/tools中可以查询到host-name，但其他dds没有participant name，**需注意**（TODO）

9. cyber只依赖hmw，hmw动态加载hmw_fastdds（done）



### 2023/4/3~2023/4/7

计划

1. cyberRT对接雨燕dds

   1. 消息类型抽象——针对雨燕dds写一个简单的UnderlayMessage

      1. 注册：participant
      2. 发：manager，rtps_transmitter
      3. 收：subscriber_listener，sub_listener

   2. 雨燕dds的问题

      1. take_next_sample传出的sample_info，有两个值没有设置

      ![](./images/雨燕dds问题.png)

      2. 自己给自己发消息，无法进入datareader的on_data_available
      
      3. 雨燕实现层的talker/listener可以互通（注意在json中配置组播和单播），但cyber不能互通
      
         1. cyber：170：talker；88：listener。先启动170。（170杀不掉）
      
            ![image-20230406111723496](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406111723496.png)
      
         2. cyber：170：listener；88：talker。先启动170。（170杀不掉）
      
            ![image-20230406111810731](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406111810731.png)
      
         3. 1，2同样的实验，88先启动，170可以kill，88kill报段错误
      
         4. hmw_gs：170：talker；88：listener。先启动170。（均可以杀掉）从第5条开始，每间隔1s发两条
      
            ![image-20230406112125227](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406112125227.png)
      
         5. hmw_gs：170：listener；88：talker。先启动170。（均可以杀掉）
      
            ![image-20230406112151979](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406112151979.png)
      
      

失败

![image-20230406175153878](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406175153878.png)



成功：

![image-20230406175749536](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406175749536.png)





当前遇到的问题总结：

【主机间，雨燕dds】

1. cyber接上雨燕dds后：服务发现ok，创建数据通信的writer/reader ok，数据通信概率性成功

2. hmw_gs的case：talker和listener可以通信，

   1. 如果listener异常退出，talker侧会向listener侧狂发UDP消息，listener侧在一段时间内（约10~25s）发送ICMP

   - talker侧

   ![image-20230406183253159](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406183253159.png)

   - listener侧

   ![image-20230406183236858](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406183236858.png)

   1. 如果listener正常退出，talker和listener侧不会发任何消息

【主机间 fastdds】

1. kill掉listener：talker以原来的周期继续发送UDP，listener侧ICMP

talker

![image-20230406183540152](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406183540152.png)

listener

![image-20230406183524587](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406183524587.png)

2. kill掉talker：talker以较慢周期（3s）发送ICMP，listener侧以较慢周期（3s）发送UDP

talker

![image-20230406183703069](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406183703069.png)

listener

![image-20230406183650832](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230406183650832.png)

纯净hmw case，测试结果：无问题

- talker: hmw_gs_talker
- listener: hmw_gs_listenern 

精简模型，测试结果：hmw_gs_talker/listener之间会出现概率性收不到消息（最新测试，未出现概率性失败。。。）

- talker: hmw_gs_talker + topology_manager
- listener: hmw_gs_listenern + topology_manager



当前现象

1. hmw_gs talker和listener测试结论

   - datawriter侧：writer自身和匹配的reader的ih均等于0

   - datareader侧：reader自身的ih=0，匹配的writer的ih正常

     ![image-20230412095334639](./images/hmwgs_case_01.png)

2. cyberRT接入gsdds的测试结论

   - 服务发现+数据通信

     - reader和writer自己的ih=0
     - writer匹配到的reader，ih=0
     - reader匹配到的writer，ih!=0

   - 数据通信

     - 成功时
       - reader能匹配到对端writer；反之匹配到

     ![](./images/cyber_gs_succ.png)

     - 不成功时
       - reader能匹配到对端writer；反之匹配不到

     ![](./images/cyber_gs_failed.png)




问题：

1. 雨燕dds试用版不支持participant获取guid

2. 雨燕dds试用版不支持participant上下线监测功能（on_participant_matched）

3. 当前hmw版本在获取dds配置文件时，仅支持一种entity一份配置，暂不支持同一种entity通过config_name解析多份Qos配置

   1. fastdds/gsdds中，均将解析到的profile固定写死（done）

4. gsdds的conf文件如何配置，需要增加描述（主要是单播和多播地址）

5. 雨燕dds试用版的writer/reader的ih=0：见上

6. 雨燕dds试用版的概率性通信失败问题：D:\02_MyDoc\05_抽象层\DDS抽象层\04_雨燕dds问题\雨燕dds通信概率性失败问题\

   华玉回复：

   ![image-20230414111528910](./images/huayu_01.png)



新的任务：

1. hmw_gs当前屏蔽了QosConverter，需解开后调试成功 (TODO)

   1. 试试hmw_gs的talker和listener中participant和writer/reader的qos用create_default的，是否通(通)

   2. 定位到：这里只要包含127.0.0.1，主机间就不能通，进程间待测试

      ![image-20230414102424458](./images/unicast_locator.png)

   3. json中，participant_qos的local_host需要配置，不配置的话，即使将CYBER_IP配置进了unicast_locator，也不行

   4. 如果必须在json中设置ip，**就无法启用localhost_only功能**（因为localhost_only只能设置unicast_locator为127.0.0.1）

   5. 已咨询华玉：

      ![image-20230414111700636](./images/huayu_2.png)

   6. 基于华玉的回复

      1. json中，partQos的localhost和unicast_list均配置为空，具体的locator在代码中设置
      2. cyber_IP设置进unicast_locator，可解决进程间，主机间通信问题
      3. 当启用localhost时，清空unicast_locator，配置127.0.0.1进locator

2. cyber接入gsdds后，进程间通信直接崩溃

   1. 未设置DOMAIN_IP和DOMAIN_ID时，不崩溃。但ctrl+c无法关闭进程

3. 编写hmw专项需求梳理（版本计划，时间节点，可测试项）(TODO)

4. fastdds接入cyber后，主机间通信成功，在talker侧开启listener直接退出程序（正常主机内node_name不能相同）



### 2023/4/17~2023/4/21

本周计划：

1. 解决雨燕dds接入cyber之后，ctrl+c无法关闭进程的问题
2. 雨燕dds接入cyner后，cyber_tools工具
3. 解决雨燕dds进程内通信问题
4. 在hmw需求评审文档中注明**雨燕dds试用版存在的风险**



1. 雨燕dds接入cyber之后，无法关闭进程问题

   已解决：transport的析构中，没有调用particiapnt_->Shutdown()，导致participant没关

2. 修复1的问题之后，cyber接入fastdds后。test_listener关闭时，pariticiapnt关闭报错

   ![image-20230417152338638](./images/cyber_fastdds_close_fail.png)

   现象：

   - 先关talker，再关listener，复现

     - talker关闭时，由于服务发现，导致reader侧调用RtpsDispatcher::DeleteSubscriber，先把reader从subs中删了，再删了subs中的元素，但topic没删。导致析构的时候删不到这个topic，从而无法删除participant

       ![image-20230417160154964](./images/cyber_bug_01.png)

   - 先关listener，再关talker，不复现

     - 直接执行RtpsDispatcher析构，subs_中所有reader和topic都不会了漏删

   解决：

   - topic_manager中，value改为struct，增加topic的引用计数
   - create_writer/reader时，topic引用计数+1
   - topicmanager增加removeTopic，仅当引用计数=0时，删除topic
   - delete_writer/reader时，topic引用计数-1，并调用RemoveTopic

3. 雨燕dds接入cyber后，启动talker/listener，再起listener，理应直接关闭，现在报段错误

   1. 问题出在transport析构中的shm_dispatcher_->Shutdown(); thread_.joinable()之后，thread_.join();之前

   2. 比较Init开始到transport析构中的shm_dispatcher_->Shutdown()之间的时间，gsdds按理说更充裕

      1. fastdds：276987307
      2. gsdds：  449349648

   3. 比较shm_disptacher从启动线程ThreadFunc到thread_.join();之前的时间

      1. fastdds：209044680
      2. gsdds：  263811354

   4. gdb不能复现，抓取coredump后堆栈损坏，定位非常困难。

   5. state.h中，加入1s延时，段错误消失

   6. 取消延时：

      1. 注释init中的TopoManager：listener不关闭，且ctrl+c关不了
      2. 解除1的注释
         1. 注释sysmo：依旧段错误

   7. 缩小模型，两个方向

      1. topo在Init之后，卡时间kill，前提是CreateNode不影响段错误的产生

         1. 测量topo_init开始到kill之前的时间：178672725 ns。init后模拟这个时间直接kill，不创建node：可以复现
         2. 取消sigint信号捕捉，topo初始化后直接clear，不复现
         3. 开启sigint信号捕捉，在信号捕捉中将topo进行clear；topo初始化后直接发sigint，复现
         4. 开启sigint信号捕捉，信号捕捉函数啥也不做；topo初始化后直接发sigint，在atexit中topo进行clear，复现
         5. 开启sigint信号捕捉，信号捕捉函数啥也不做；topo初始化后直接发sigint，在atexit中啥也不做：不段错误，无法结束进程

      2. 基于1中的测试，尝试在hmw_withTopo中进行复现

         1. 不能复现。对比二者的线程模型，发现test_listener中有scheduler中的线程

            ![](./images/threads.png)

         2. 去掉3个manager：只有1个线程，不段错误

         3. 去掉serviceManager，依然有25个线程，段错误
      
         4. 去掉service/channel manager，只有1个线程，不段错误
      
         5. 去掉node/service，依然有25个线程，段错误————说明除了主线程外，其余24个线程都是channelmanager产生的
      
            1. pariticipant创建后，有22个线程
      
      3. 对端的topo狂发消息，增加段错误的概率
      
      4. 定位的第4天，使用雨燕API复现问题：
      
         ![image-20230421112823274](./images/comm_with_gs.png)
      
         ![image-20230421150728302](./images/comm_with_gs_2.png)
      
   8. 结论：雨燕试用版dds使用不稳定，暂不继续深究。在cyber的state.h加延时1s，规避问题

4. 雨燕dds试用版目前做不到接入cyber后的进程间通信

   ![image-20230421181545975](./images/huayu_3.png)



### 2023/4/23~2023/4/26

本周计划：

1. hmw第一个迭代版本的系统设计，需求文档
2. 手写对fastdds的消息类型抽象，cpp和h文件——UnderlayMessage

### 2023/4/26~2023/5/12

见《消息类型开发》

### 2023/5/15~2023/5/19

本周任务：

1. hmw专项过点
2. 提交专利



任务（周一到周三）

1. 将adsp-com项目的cyber_com_dev分支合入cyber_com_dev_mj分支（done 安全库顺序搞反，浪费大量时间）
2. 验证cyber_tools(done，可以做到兼容老版本，无论是case为新版本tool为老版本，还是case为老版本tool为新版本)
3. 验证localhost，修改使用文档（done，文档无需修改，使用方式不变，依然是如下两种）
   1. 修改环境变量的方式：export ADS_LOCALHOST_ONLY=1：成功
   2. 配置文件方式：成功
4. 验证节点隔离功能，修改使用文档（done）
   1. localhost_only见上
   2. multicast_locatorq：直接添加到多部地址list中，不影响功能
   3. discovery_config：仅在init.cc中修改环境变量，不影响
5. 将env_check_tools的fastdds接口替换为hmw接口（不用替换。且env_check_tool可以运行成功）
6. 增加hmw_imp和hmw_msg_imp默认实现路径（done）
7. cyber的init封装为可调用对象，在Node第一次被创建时，执行(done)
   1. 因为有一些依赖了cyber的应用程序在init后执行fork，而现在init中增加了fastdds的启动，会创建线程，多线程在fork后无法正常工作



### 2023/5/23~2023/5/26

本周任务：

1. hmw第一轮测试已经回归，让黄欢欢重新提测（done）
2. cyclonedds的participantMonitor功能测试，看看是否满足要求（5.29已验证）
3. cyclonedds接入hmw，接入cyberRT



下周：

1. 改造idl定义seq的数据结构，避免拷贝

### 2023/5/29~2023/6/2

本周任务

1. 开展hmw第二轮的sd评审
2. cyberRT通过hmw接入cyclonedds调通
3. 如果有时间，优化idl的sequence定义
4. 增加hmw默认配置文件，梳理hmw中所有配置文件的路径
5. 环境变量优化



已完成：

1. cyberRT对接hmw_cyclonedds过程中的问题
   1. HmwUnderlayMessage在构造cyclone的UnderlayMessage时，需要用UnderlayMessage.h中定义的alloc和free，不能直接malloc和free
   2. hmw_cyclonedds中take和read改造。cyclone的read和take当没有msg时，rc=0，valid_data=1，在cyberRT中死循环
   3. cyclonedds要接受到历史消息的话，除了正确配置qos，还需要在idl中加@key，保证每个msg的key字段变化（即不同的instance可保存，同一instance的各个sample不能保存）

### 2023/6/5~2023/6/9

本周计划：

1. 调通cyberRT对接hmw_cyclonedds的基本通信

2. 优化idl的sequence定义

   优化前：

   ![image-20230607093708872](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230607093708872.png)



cyclone对接cyberRT问题

1. talker/listener关闭时，报domain_participant关闭失败**（done）**

   1. 给hmw_cyclone删pub，sub，reader，writer，topic加上了dds_delete（之前没加）
   2. 先关的，reader删除失败，后关的，sub删除失败
   3. 已定位，原因是hmw_cyclonedds中同一domain不能两次创建domain_config。增加DomainConfigMap管理domain和domainconfig，问题解决

2. talker只保留writer，listener只保留reader。listener启动后直接段错误（done）

   由于participant的userdata本没有东西，由设置了present，导致double_free，删掉userdata的present。完成后，talker对listner的段错误解决

   ![image-20230605195824057](./images/cyc_qos_3.png)

   ![image-20230605195841032](./images/cyc_qos_4.png)

3. talker关闭再重启，listener侧段错误（done）

4. hmw_cyclone的Qos中，如果writer/reader的qos_present启用了user_data，会导致talker启动时段错误（暂不解决，规避）

   1. participant用dal_create_default_participant_qos或HMW_DEFAULT_DOMAIN_PARTICIPANT_QOS，均复现

   2. manager中writer/reader使用HMW_DEFAULT_XXX_QOS，不复现；使用create_default_xxx_qos，复现

      规避方案：

      ![image-20230605170506762](./images/cyc_qos_1.png)

      出现问题时，hmw_cyclone实现层的c_writer变了，看起来像是内存踩踏：

      ![image-20230605170506762](./images/cyc_qos_2.png)

5. hmw_message优化sequence<octet>后，对接cyber，在数据通信消息析构时出现double free

   服务发现消息

   ![image-20230607160612788](./images/msg_opt_1.png)

   数据通信消息

   ![image-20230607160506474](./images/msg_opt_2.png)

   解决：

   不手动干预消息释放，调用提供的free函数处理

   ![image-20230607161550396](./images/msg_opt_3.png)

### ? ~ 2023/8/2

消息类型自定义方案改造



### 2023/8/3

1. 设计配置文件设置方案，确定Qos如何生效（TODO 画流程图）

   > 如何指定配置文件？
   >
   > 1. 环境变量
   > 2. 调用API,指定配置文件的path（   ${DAL_CONFIG_PATH}   ）
   >
   > 优先级：1 < 2
   >
   > 环境变量是否生效：如果环境变量指定的conf文件不存在，则调用api会生效；如果环境变量指定的conf文件存在，则调用
   >
   >  
   >
   > Qos如何生效
   >
   > 1. fasdds：代码/conf 二选一。conf配置了且成功加载了，代码中的配置就无效；
   > 2. rtidds：代码/conf 二选一。conf配置了且成功加载了，代码中的配置就无效；
   > 3. cyclonedds：代码。cyclonedds的conf不能配置Qos
   >
   >  
   >
   > 使用推荐：
   >
   > Qos均在代码中设置。需要临时修改Qos时，再指定配置文件

2. 落实这个方案
