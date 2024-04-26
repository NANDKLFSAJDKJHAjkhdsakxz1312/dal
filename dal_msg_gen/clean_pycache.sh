#!/bin/bash
# Usage: ./clean_pycache.sh
# Description: clean python cache file

find . | grep -E "(__pycache__|\.pyc|\.pyo$)" | xargs rm -rf