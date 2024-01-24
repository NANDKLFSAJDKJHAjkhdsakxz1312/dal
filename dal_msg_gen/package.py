#
# Copyright 2024, Black Sesame Technologies
#
# SPDX-License-Identifier: BSD-2-Clause
#

import os
import subprocess

def remove_trailing_slash(input_string):
    while input_string.endswith('/') or input_string.endswith('\\'):
        input_string = input_string[:-1]
    return input_string

def package(path):
    path = remove_trailing_slash(path)
    pkg_name = os.path.basename(path)

    current_dir = os.path.dirname(os.path.abspath(__file__))
    build_dir = os.path.join(current_dir, 'build')
    build_dir_abs = os.path.abspath(build_dir)

    cmake_dir = build_dir_abs + "/" + pkg_name

    cmd = "cd " + cmake_dir + " &&" + "rm -rf build/" + " && " + "mkdir build" + " && " + "cd build" + " && " + "cmake .." + " && " + "make -j2"
    ret = subprocess.run(cmd, shell=True, encoding="utf-8")
    if ret.returncode == 0:
        print("generating shared lib succeed.")
    else:
        print("generating shared lib failed.")
