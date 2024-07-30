#!/bin/bash
# Description

# 获取当前目录的名称
current_dir=$(basename "$PWD")

# 检查当前目录是否名为 dal_msg_gen
if [ ! "$current_dir" = "dal_msg_gen" ]; then
  echo "Current directory is not dal_msg_gen. Please cd to dal/dal_msg_gen and run this sh script."
  return  
fi

# 检查是否提供了参数
if [ -z "$1" ]; then
  echo "Error: No msg package path provided. Usage: $0 <path>"
  return
fi

# 获取路径参数
path=$1
PKG_NAME=$(basename "$path")

# 检查路径是否存在，不存在则输出错误并退出
if [ ! -e "$path" ]; then
  echo "Error: Path '$path' does not exist."
  return
fi

python3 main_andriod.py $path

# 检查编译命令是否成功执行
if [ $? -eq 0 ]; then
  echo "Python Build succeeded."
else
  echo "Python Build failed."
  return
fi

cd ..

mma

# 检查编译命令是否成功执行
if [ $? -eq 0 ]; then
  echo "Soong Build succeeded."
else
  echo "Soong Build failed."
  return
fi

# 定义目标目录
TARGET_DIR="./dal_msg_gen/build/libs/${PKG_NAME}"

# 如果目录不存在则创建
[ -d "$TARGET_DIR" ] || mkdir -p "$TARGET_DIR"

base_path="../../../../../out/target/product/c1200/vendor/lib64/"

source_file1="${base_path}lib${PKG_NAME}__dalidl_typesupport_cpp.so"
source_file2="${base_path}lib${PKG_NAME}__dalidl_typesupport_fastrtps_cpp.so"
source_file3="${base_path}lib${PKG_NAME}__dalidl_typesupport_introspection_cpp.so"

# echo "${PKG_NAME}"
# echo "${source_file1}"
# echo "${source_file2}"
# echo "${source_file3}"

move_and_cd() {
    echo "Android.bp.bk is recoverd to Android.bp."
    mv Android.bp.bk Android.bp && cd ./dal_msg_gen
}

if [ ! -f "$source_file1" ]; then
  echo "Source file $source_file1 does not exist."
  move_and_cd
  return 1
fi

if [ ! -f "$source_file2" ]; then
  echo "Source file $source_file2 does not exist."
  move_and_cd
  return 1
fi

if [ ! -f "$source_file3" ]; then
  echo "Source file $source_file3 does not exist."
  move_and_cd
  return 1
fi

cp "$source_file1" ${TARGET_DIR}
cp "$source_file2" ${TARGET_DIR}
cp "$source_file3" ${TARGET_DIR}


move_and_cd
