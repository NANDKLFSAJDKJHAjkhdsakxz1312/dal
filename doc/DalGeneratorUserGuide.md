# dal-generator

## 简介

`dal-generator`是`dal`中自定义消息类型的工具，用户可以编写`idl`文件，然后使用`dal-generator`生成`dal`可以使用的，代表消息类型的头文件和共享库。

## idl文件定义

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



## 代码生成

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

      ![image-20230810173433605](./images/gen_header.png)

      使用方式：用户将以package名的目录拷贝到自己的项目路径下，在cmake中包含目录即可

   2. 共享库

      生成路径：`${dal项目路径}/dal_msg_fen/build/{package名}/build`

      共享库包含3个：

      ```
      lib${package名}__dalidl_typesupport_cpp.so
      lib${package名}__dalidl_typesupport_fastrtps_cpp.so
      lib${package名}__dalidl_typesupport_introspection_cpp.so
      ```

      ![image-20230810173004362](./images/gen_lib.png)

      使用方式：用户将生成的共享库拷贝到应用程序同一目录，或者拷贝到/usr/lib下即可

   

4. 用户使用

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

