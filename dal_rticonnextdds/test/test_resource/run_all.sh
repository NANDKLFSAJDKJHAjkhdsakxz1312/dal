#!/bin/bash

# 初始化计数器
success_count=0
failure_count=0
failed_tests=()

# 遍历当前目录中符合命名模式的所有测试程序
for test_file in ./dal_rticonnextdds_test_*; do
    if [[ -x "$test_file" ]]; then  # 检查文件是否可执行
        echo "Running $test_file..."
        
        # 运行测试程序并获取返回码
        "$test_file"
        result=$?

        # 判断测试结果
        if [[ $result -eq 0 ]]; then
            ((success_count++))
            echo "$test_file PASSED"
        else
            ((failure_count++))
            echo "$test_file FAILED"
            failed_tests+=("$test_file")
        fi
    else
        echo "$test_file is not executable or does not exist."
    fi
done

# 输出测试结果
echo "--------------------------------"
echo "Total tests run: $((success_count + failure_count))"
echo "Success count: $success_count"
echo "Failure count: $failure_count"

# 如果有失败的测试，列出失败的测试名称
if [[ $failure_count -gt 0 ]]; then
    echo "Failed tests:"
    for failed_test in "${failed_tests[@]}"; do
        echo "$failed_test"
    done
fi
