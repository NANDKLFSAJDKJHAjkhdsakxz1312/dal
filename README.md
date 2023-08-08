# dal

## 目录结构

```txt
dal
├── dal                      # 抽象层接口，数据结构定义。编译生成libdal.so，对app提供依赖
├── dal_fastdds              # 抽象层fastdds实现。编译生成libdal_fastdds.so
|—— dal_greenstonedds        # 抽象层greenstonedds实现。编译生成libdal_greenstonedds.so
├── dal_cyclonedds           # 抽象层cyclonedds实现。编译生成libdal_cyclonedds.so
├── dal_rticonnextdds        # 抽象层cyclonedds实现。编译生成libdal_cyclonedds.so
├── dal_msg                  # 提供对自定义消息类型的支持，针对每个DDS实现都会生成相应的动态库
├── dal_msg_gen              # 自定义消息类型工具包，基于用户提供的idl文件，生成头文件和动态库
└── CMakeLists.txt
```

