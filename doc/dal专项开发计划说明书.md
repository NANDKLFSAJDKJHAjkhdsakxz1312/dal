# hmw专项开发计划说明书

| **修订记录/Revision History** | **修订日期/Date** | **作成者/Author** | **审批者/Approver** |
| ----------------------------- | ----------------- | ----------------- | ------------------- |
| *初稿作成*                    | 2023-04-17        | Ma Jia            |                     |
|                               |                   |                   |                     |

## 需求列表

说明：雨燕dds当前为试用版，某些功能不支持，具体信息见系统设计文档

| 功能名称               | 需求编号 | **需求内容**                                                 | 交付时间  |
| ---------------------- | -------- | ------------------------------------------------------------ | --------- |
| hmw抽象层              | 1        | hmw数据结构和接口                                            | 已交付    |
| hmw实现层和cyberRT接入 | 2        | hmw_fastdds实现层——hmw_fastdds接口实现                       | 2023/5/5  |
|                        | 3        | hmw_fastdds实现层——单元测试，通信case跑通                    | 2023/5/5  |
|                        | 4        | hmw_fastdds实现层——hmw_fastdds通过hmw接入cyberRT             | 2023/5/5  |
|                        | 5        | hmw_greenstone实现层——hmw_greenstone接口实现                 | 2023/5/19 |
|                        | 6        | hmw_greenstone实现层——单元测试，通信case跑通                 | 2023/5/19 |
|                        | 7        | hmw_greenstone实现层——hmw_greenstone通过hmw接入cyberRT       | 2023/5/19 |
|                        | 8        | hmw_cyclonedds实现层——hmw_cyclonedds接口实现                 | 2023/6/2  |
|                        | 9        | hmw_cyclonedds实现层——单元测试，通信case跑通                 | 2023/6/2  |
|                        | 10       | hmw_cyclonedds实现层——hmw_cyclonedds通过hmw接入cyberRT       | 2023/6/2  |
|                        | 11       | hmw_connextdds实现层——hmw_connextdds接口实现                 | 2023/6/16 |
|                        | 12       | hmw_connextdds实现层——单元测试，通信case跑通                 | 2023/6/16 |
|                        | 13       | hmw_connextdds实现层——hmw_connextdds通过hmw接入cyberRT       | 2023/6/16 |
| hmw消息类型抽象        | 14       | 针对cyberRT使用到的数据类型，手动编写数据类型抽象层，加载对应dds的消息类型 | 2023/6/16 |
|                        | 15       | 实现消息类型代码生成工具，支持idl中定义简单数据类型          | 2023/5/19 |
|                        | 16       | 实现消息类型代码生成工具，支持idl中定义复杂类型              | 2023/6/2  |
|                        | 17       | 实现消息类型代码生成工具，支持idl中的部分注解                | 2023/6/16 |

#### 1. hmw数据结构和接口

##### 交付条件

1. 定义的接口和数据结构覆盖dds规格
2. 单元测试覆盖已实现的数据结构测试，通过单元测试
3. 可通过环境变量加载实现层

#### 2. hmw_fastdds实现层——hmw_fastdds接口实现

1. 实现系统设计中已定义的接口
2. 针对实现的接口编写单元测试，通过所有单元测试
3. 可通过fastdds提供的xml文件，加载各Entity的Qos配置

#### 3. hmw_fastdds实现层——单元测试，通信case跑通

1. 设计基本的pub/sub通信模型并调试通过
2. 调通原生fastdds支持的通信模型（范围为进程内，进程间，主机间中的一种或几种）

#### 4. hmw_fastdds实现层——hmw_fastdds通过hmw接入cyberRT

1. 接入后，cyberRT可实现原生的通信模式（进程内，进程间，主机间）
2. 接入hmw后的cyberRT程序可以与接入hmw前的cyberRT程序互通
3. 接入后，cyberRT可指定fastdds的xml配置文件路径，并加载配置
4. 接入后，cyberRT可正常使用service/client功能
5. 接入后，cyberRT可正常使用cyber_node/channel/service等tools工具
6. 接入后，cyberRT可正常使用节点隔离功能（配置项从cyber.pb.conf转移到xml中）

#### 5. hmw_greenstone实现层——hmw_greenstone接口实现

1. 实现系统设计中已定义的接口
2. 针对实现的接口编写单元测试，通过所有单元测试
3. 可通过雨燕提供的json文件，加载各Entity的Qos配置

#### 6. hmw_greenstone实现层——单元测试，通信case跑通

1. 设计基本的pub/sub通信模型并调试通过
2. 调通原生fastdds支持的通信模型（范围为进程内，进程间，主机间中的一种或几种）

#### 7. hmw_greenstone实现层——hmw_greenstone通过hmw接入cyberRT

1. 接入后，cyberRT可实现原生的通信模式（进程内，进程间，主机间）
2. 接入后，cyberRT可指定greenstonedds的json配置文件路径，并加载配置
3. 接入后，cyberRT可正常使用service/client功能
4. 接入后，cyberRT可正常使用cyber_node/channel/service等tools工具
5. 接入后，cyberRT可正常使用节点隔离功能（配置项从cyber.pb.conf转移到json中）

#### 8. hmw_cyclonedds实现层——hmw_cyclonedds接口实现

1. 实现系统设计中已定义的接口
2. 针对实现的接口编写单元测试，通过所有单元测试
3. 可通过cyclonedds提供的xml文件，加载配置

#### 9. hmw_cyclonedds实现层——单元测试，通信case跑通

1. 设计基本的pub/sub通信模型并调试通过
2. 调通原生cyclonedds支持的通信模型（范围为进程内，进程间，主机间中的一种或几种）

#### 10. hmw_cyclonedds实现层——hmw_cyclonedds通过hmw接入cyberRT

1. 接入后，cyberRT可实现原生的通信模式（进程内，进程间，主机间）
2. 接入后，cyberRT可指定cyclonedds的xml配置文件路径，并加载配置
3. 接入后，cyberRT可正常使用service/client功能
4. 接入后，cyberRT可正常使用cyber_node/channel/service等tools工具
5. 接入后，cyberRT可正常使用节点隔离功能

#### 11. hmw_connextdds实现层——hmw_connextdds接口实现

1. 实现系统设计中已定义的接口
2. 针对实现的接口编写单元测试，通过所有单元测试
3. 可通过connextdds提供的xml文件，加载配置

#### 12. hmw_connextdds实现层——单元测试，通信case跑通

1. 设计基本的pub/sub通信模型并调试通过
2. 调通原生connextdds支持的通信模型（范围为进程内，进程间，主机间中的一种或几种）

#### 13. hmw_connextdds实现层——hmw_connextdds通过hmw接入cyberRT

1. 接入后，cyberRT可实现原生的通信模式（进程内，进程间，主机间）
2. 接入后，cyberRT可指定connextdds的xml配置文件路径，并加载配置
3. 接入后，cyberRT可正常使用service/client功能
4. 接入后，cyberRT可正常使用cyber_node/channel/service等tools工具
5. 接入后，cyberRT可正常使用节点隔离功能

#### 14. 针对cyberRT使用到的数据类型，手动编写数据类型抽象层，加载对应dds的消息类型

1. 针对cyberRT使用的UnderlayMessage类型，在当前已经支持的dds中，将其打包为共享库，
2. 手动编写数据类型抽象层代码，在cyber中按dds类型加载实际数据类型

#### 15. 实现消息类型代码生成工具，支持idl中定义简单数据类型

阶段1：支持idl中定义简单数据类型，包含

- char
- octet
- boolean
- float
- double
- int8，uint8
- short（int16），unsigned short（uint16）
- long（int32），unsigned long（uint32）
- long long（int64），unsigned long long（uint64）
- string

#### 16. 实现消息类型代码生成工具，支持idl中定义复杂类型

阶段2：支持idl中定义复杂类型

- struct
- struct inheritance
- union
- enum
- array
- unbounded sequence

#### 17. 实现消息类型代码生成工具，支持idl中的部分注解

阶段3：支持IDL中的注解

- @key

## 功能简介

### 第一阶段：hmw抽象层和实现层功能开发

dds抽象层位于上层软件框架（包括但不仅限于CyberRT）及dds具体实现（fastDDS，cycloneDDS etc）之间，其主要作用有二：

1. 消除上层软件框架对dds具体实现的直接依赖
2. 上层框架可切换dds实现

层级关系：

- 对上：供cyberRT，或者其他软件框架调用。上层软件框架只需依赖dds抽象层的接口与基础数据结构，无需关注dds具体实现
- 对下：提供dds抽象层针对不同dds的实现

![image-20230111102111278](./images/build.png)

### 第二阶段：cyberRT对接hmw

- 将cyberRT对fastdds的直接依赖，替换为对hmw的依赖
- 可通过环境变量切换hmw的实现

### 第三阶段：消息类型抽象

需求背景：针对同一msg类型，不同dds基于idl生成的消息类型文件不同。依赖了hmw的应用程序中不得不根据dds类型，使用不同的消息类型的class/struct，导致依赖混乱，难以维护

解决策略：

- 生成C/C++风格的h文件，定义了【抽象msg类型】的类，其中包含的信息
- 生成C/C++风格的src文件，定义了【抽象msg类型】类中函数的具体实现
- 生成msg适配层，打包成共享库。目的是适配【抽象msg类中的函数】和【msg类型实际函数】

层级关系：

- 对上，统一【抽象msg类型】的所有API
- 对下，适配不同dds的idl生成类型的风格

![](./images/消息类型适配方案.png)

## 第三方依赖

| 模块名称      | 依赖方式 | LICENSE | 用途                   | 来源     |
| ------------- | -------- | ------- | ---------------------- | -------- |
| fastdds       | 共享库   |         | dds实现                | 开源软件 |
| greenstonedds | 共享库   |         | dds实现                | 试用版   |
| cyclonedds    | 共享库   |         | dds实现                | 开源软件 |
| rticonnextdds | 共享库   |         | dds实现                | 试用版   |
| python        | 应用程序 |         | 消息类型抽象层代码生成 | 开源软件 |
| tinyxml2      | 共享库   |         | cyberRT中加载xml配置   | 开源软件 |

## 交付清单

| 交付项            | 交付版本 | 说明 |
| ----------------- | -------- | ---- |
| hmw               | 专项版本 |      |
| hmw_fastdds       | 专项版本 |      |
| hmw_greenstonedds | 专项版本 |      |
| hmw_cyclonedds    | 专项版本 |      |
| hmw_connextdds    | 专项版本 |      |
| hmw_idl_gen       | 专项版本 |      |

## 参考文档/规范

【1】[DDS API — Fast DDS 2.6.1 documentation (eprosima.com)](https://fast-dds.docs.eprosima.com/en/v2.6.1/)

【2】[Eclipse Cyclone DDS 0.11.0 documentation — Eclipse Cyclone DDS, 0.11.0](https://cyclonedds.io/docs/cyclonedds/latest/)

【3】[Documentation | Data Distribution Service (DDS) Community RTI Connext Users](https://community.rti.com/documentation)

【4】[Data Distribution Service (DDS) (omg.org)](https://www.omg.org/spec/DDS/1.4/PDF)

