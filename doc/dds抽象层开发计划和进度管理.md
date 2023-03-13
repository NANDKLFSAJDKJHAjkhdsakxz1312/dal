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

   1. hmw添加make install（done）
   
   2. manager
   
   3. participant
   
   4. rtps_transmitter
   
   5. rtps_dispatcher
   
   6. topologymanager
   
   7. （难点）dds抽象层中的listener的回调函数如何访问到外界？（done）
   
      1. fastdds中，c++下，用户可以自行继承Listener，重写后的on_xxx_callback也能访问到Listener的对象
      2. hmw提供的c风格callback，无法访问到除callback入参之外的资源
      3. 解决方式：hmw的callback提供void\*，on_xxx_callback传入这个 void\*，为callback提供访问外部资源的能力
   



week2

1. 3.6这一周：先把不包含以下3个功能的cyber编译并调试通过（done）

   1. 无participantListener的监测particiapnt（进程）异常下线功能（TODO）
   2. qos暂不支持fastdds特有的策略
   3. RtpsTransmitter在write时，不带WriteParams
   4. 不使用TopicManager
   5. 屏蔽participant qos中节点隔离功能

2. 解决ctrl+c时，无法delete_datareader_listener的问题：已解决：redmine32054（done）

3. 测试cyclonedds监测participant下线的方案（done）

   1. eboasson提供了listtopics的例程：cyclonedds/examples/listtopics/listtopics.c

   2. 启动例程后，再启动HelloworldPublisher：系开启topic discovery

       ![image-20230308170142497](C:\Users\dell\AppData\Roaming\Typora\typora-user-images\image-20230308170142497.png)

   3. 根据eboasson建议，创建reader监听DDS_BUILTIN_TOPIC_DCPSPARTICIPANT的消息，

      1. info.valid_data==true：接收到正常sample
      2. info.instance_state == DDS_NOT_ALIVE_DISPOSED_INSTANCE_STATE：participant下线，对应内置topic的writer下线前dispose
      3. 代码传到hmw/cyclonedds

4. 设计监测participant下线的接口

   想法：

   1. OnParticipantChange在任何dds实现中均作为participant上线/异常下线的回调函数
   2. OnParticipantChange传入struct，struct中包含① participant_name ② guid，保留①是为了兼容原生cyber

   TODO：
   研究guid中什么字段表示host，什么字段表示pid，什么字段表示同一个DomainParticipant下的entity



TODO：将hmw中的string_t修改为hmw_string_t



week3

participant_listener改造

1. 当前将participant_name的设置取消了，导致Topology_manager的participant的名称在fastdds中为默认“RTPSParticipant”

   暂不将participant_name恢复为host+ip，维持现状，先调通participant上下线时使用guid来维护拓扑的功能

2. 3个manager的OnTopoModuleLeave改造

   1. 加参数

3. TopoModuleCacheProcess改造

