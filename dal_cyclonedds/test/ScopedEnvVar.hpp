// ScopedEnvVar.hpp
#ifndef SCOPED_ENV_VAR_HPP
#define SCOPED_ENV_VAR_HPP

#include <cstdlib>
#include <optional>
#include <string>

class ScopedEnvVar {
public:
    ScopedEnvVar(const std::string& name, const std::string& value) : name_(name) {
        const char* old_value = std::getenv(name.c_str());
        if (old_value) {
            old_value_ = old_value;
        }
        setenv(name.c_str(), value.c_str(), 1);
    }

    ~ScopedEnvVar() {
        if (old_value_.has_value()) {
            setenv(name_.c_str(), old_value_->c_str(), 1);
        } else {
            unsetenv(name_.c_str());
        }
    }

private:
    std::string name_;
    std::optional<std::string> old_value_;
};

class EnvVarEnvironment : public ::testing::Environment {
public:
    EnvVarEnvironment(const std::string& name, const std::string& value)
        : name_(name), value_(value) {}

    // 在所有测试运行前调用，设置环境变量
    void SetUp() override {
        setenv(name_.c_str(), value_.c_str(), 1);
    }

    // 在所有测试运行后调用，清除环境变量
    void TearDown() override {
        unsetenv(name_.c_str());
    }

private:
    std::string name_;
    std::string value_;
};

#endif // SCOPED_ENV_VAR_HPP
