project(hellowordData LANGUAGES C)
cmake_minimum_required(VERSION 3.10)

add_library(HelloWorldData_Msg SHARED HelloWorldData.c)
