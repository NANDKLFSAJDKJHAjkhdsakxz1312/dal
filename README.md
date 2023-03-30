# hmw

## 目录结构

```txt
hmw
├── hmw                      # 抽象层接口，数据结构定义。编译生成libhmw.so，对app提供依赖
├── hmw_fastdds              # 抽象层fastdds实现。编译生成libhmw_fastdds.so
|—— hmw_greenstonedds        # 抽象层greenstonedds实现。编译生成libhmw_greenstonedds.so
├── hmw_cyclonedds           # 抽象层cyclonedds实现。编译生成libhmw_cyclonedds.so
├── TestCases                # 测试用例
└── CMakeLists.txt
```

