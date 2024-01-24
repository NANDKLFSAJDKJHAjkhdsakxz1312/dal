/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <type_traits>
#include "dal_msg/dalidl_runtime_cpp/traits.hpp"
#include "dalidl_typesupport_cpp/message_type_support.hpp"

template <typename MessageT>
constexpr
	typename std::enable_if_t<
		dalidl_generator_traits::is_message<MessageT>::value,
		const dalidl_message_type_support_t &>
	get_message_type_support_handle()
{
	auto handle = dalidl_typesupport_cpp::get_message_type_support_handle<MessageT>();
	if (!handle)
	{
		throw std::runtime_error("Type support handle unexpectedly nullptr");
	}
	return *handle;
}