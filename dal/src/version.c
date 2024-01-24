/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma GCC push_options
#pragma GCC diagnostic push
#pragma GCC optimize (0) //避免编译器优化
#pragma GCC diagnostic ignored "-Wunused-variable" //避免unused-variable warning
static const char *g_lib_ver=LIB_VERSION;
static const char *g_lib_git=GIT_VERSION;
#pragma GCC diagnostic pop
#pragma GCC pop_options

