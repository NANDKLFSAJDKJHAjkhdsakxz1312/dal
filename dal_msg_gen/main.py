#
# Copyright 2024, Black Sesame Technologies
#
# SPDX-License-Identifier: BSD-2-Clause
#

import sys
from code_gen import code_gen
from cmake_gen import cmake_gen
from package import package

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

    # generate cmakelists.txt file
    cmake_gen(path)

    # Packaging as a shared library
    package(path)