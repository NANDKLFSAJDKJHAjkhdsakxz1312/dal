# hmw

## 目录结构

```txt
hmw
├── hmw                      # 抽象层接口，数据结构定义。编译生成libhmw.so，对app提供依赖
├── hmw_fastdds              # 抽象层fastdds实现。编译生成libhmw_fastdds.so
|—— hmw_greenstonedds        # 抽象层greenstonedds实现。编译生成libhmw_greenstonedds.so
├── hmw_cyclonedds           # 抽象层cyclonedds实现。编译生成libhmw_cyclonedds.so
├── hmw_rticonnextdds        # 抽象层cyclonedds实现。编译生成libhmw_cyclonedds.so
├── hmw_msg                  # 提供对自定义消息类型的支持，针对每个DDS实现都会生成相应的动态库
├── hmw_msg_gen              # 自定义消息类型工具包，基于用户提供的idl文件，生成头文件和动态库
└── CMakeLists.txt
```

