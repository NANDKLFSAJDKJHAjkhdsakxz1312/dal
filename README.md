# hmw

## 目录结构

```txt
hmw
├── hmw                      # 抽象层接口，数据结构定义。编译生成libhmw.so，对app提供依赖
│   └── CMakeLists.txt
├── hmw_fastdds              # 抽象层fastdds实现。编译生成libhmw_fastdds.so
│   └── CMakeLists.txt
├── hmw_cyclonedds           # 抽象层cyclonedds实现。编译生成libhmw_cyclonedds.so
│   └── CMakeLists.txt
├── TestCases                # 测试用例
│   └── CMakeLists.txt
└── CMakeLists.txt
```

