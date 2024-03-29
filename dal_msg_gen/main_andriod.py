#
# Copyright 2024, Black Sesame Technologies
#
# SPDX-License-Identifier: BSD-2-Clause
#

import sys
from code_gen import code_gen
from cmake_gen import cmake_gen
from package import package
from modify_android_bp import modify_android_bp

if __name__ == '__main__':
    if len(sys.argv) > 1:
        path = sys.argv[1]
    else:
        print("Error! please provide package path.")
        sys.exit(1)
    
    # use dalidl to generate msg class type files and typesupport files
    ret = code_gen(path)
    if ret != 0:
        print("code_gen failed. stopped!" , end='\n', file=sys.stderr, flush=True)
        sys.exit(1)
    
    # modify Andriod.bp
    ret = modify_android_bp(path)
    if ret != 0:
        print("modify_android_bp failed. stopped!" , end='\n', file=sys.stderr, flush=True)
        sys.exit(1)
