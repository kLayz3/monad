#pragma once

#include "typedefs.hxx"

#include <memory>
#include <typeinfo>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <ostream>
#include <sstream>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

#ifndef _MSC_VER
#	include <cxxabi.h>
#endif

#ifndef FMT_HEADER_ONLY
#define FMT_HEADER_ONLY
#endif

#include "../fmt/format.h"
#include "../fmt/ranges.h"
#include "../fmt/color.h"
#include "../fmt/ostream.h"

#ifndef __FILE_NAME__
#	ifdef __unix__
#		define __FILE_NAME__ (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)
#	elif defined(__WIN32) || defined(WIN32)
#		define __FILE_NAME__  (strrchr(__FILE__, '\\') ? strrchr(__FILE__, '\\') + 1 : __FILE__)
#	else
#		define __FILE_NAME__ __FILE__
#	endif
#endif

namespace mnd::style {

inline constexpr auto green        = ::fmt::fg(::fmt::terminal_color::green);
inline constexpr auto cyan         = ::fmt::fg(::fmt::terminal_color::cyan);
inline constexpr auto bold_red     = ::fmt::fg(::fmt::terminal_color::bright_red)     | ::fmt::emphasis::bold;
inline constexpr auto bold_cyan    = ::fmt::fg(::fmt::terminal_color::bright_cyan)    | ::fmt::emphasis::bold;
inline constexpr auto bold_yellow  = ::fmt::fg(::fmt::terminal_color::bright_yellow)  | ::fmt::emphasis::bold;
inline constexpr auto bold_magenta = ::fmt::fg(::fmt::terminal_color::bright_magenta) | ::fmt::emphasis::bold;

} // namespace mnd::style

#define WARN(...) \
	do { \
		::fmt::print(stderr, "{}:{} => {}", \
			::fmt::styled(__FILE_NAME__, ::mnd::style::green), \
			::fmt::styled(__LINE__, ::mnd::style::cyan), \
			::fmt::format(__VA_ARGS__)); \
	} while(0)

#define YELL(...) \
	do { \
		::fmt::print(stderr, "{}:{} => {}", \
			::fmt::styled(__FILE_NAME__, ::mnd::style::green), \
			::fmt::styled(__LINE__, ::mnd::style::cyan), \
			::fmt::styled(::fmt::format(__VA_ARGS__), ::mnd::style::bold_red)); \
	} while(0)

#define ERROR(...) \
	do { \
		YELL(__VA_ARGS__); \
		fputc('\n', stderr); \
		std::abort(); \
	} while(0)

#define MND_THROW(...) \
	do { \
		throw std::runtime_error(::fmt::format("\n{}:{} => {}", \
			::fmt::styled(__FILE_NAME__, ::mnd::style::green), \
			::fmt::styled(__LINE__, ::mnd::style::cyan), \
			::fmt::styled(::fmt::format(__VA_ARGS__), ::fmt::fg(::fmt::rgb{252, 110, 242})))); \
	} while(0)

namespace mnd {

/* Returns the name of the type passed, also adding
 * ref-cv qualifiers. Demangles templated types, too :-)
 * To print type of an entity `a`, just do:
 *   mnd::type_name<decltype(a)>();
 * This works only for entities, not for expressions!
 * https://en.cppreference.com/cpp/language/decltype §1 */
template<typename T>
MND_NEVER_INLINE std::string type_name() {
	using U = std::remove_reference_t<T>;

	std::unique_ptr<char, void(*)(void*)> own(
#ifndef _MSC_VER
		abi::__cxa_demangle(typeid(U).name(), nullptr,
			nullptr, nullptr),
#else
		nullptr,
#endif
		std::free
	);
	std::string r = (own) ? own.get() : typeid(U).name();
	if constexpr(std::is_const_v<U>)
		r += " const";
	if constexpr(std::is_volatile_v<U>)
		r += " volatile";
	if constexpr(std::is_lvalue_reference_v<T>)
		r += "&";
	else if constexpr(std::is_rvalue_reference_v<T>)
		r += "&&";
	return r;
}

#define MND_SELF_TYPE_NAME \
	::mnd::type_name<std::remove_cv_t<std::remove_reference_t<decltype(*this)>>>()
#define MND_SELF_TYPE_CSTR MND_SELF_TYPE_NAME.c_str()

/* Format tuple elements with indices [first, last>. Handles nested tuples, too! */
template<typename... Ts>
std::ostream& print_tuple(
	std::ostream& os,
	const std::tuple<Ts...>& tup,
	size_t first = 0,            // first index to print
	size_t last  = sizeof...(Ts) // first-after-last index to print.
) {
	using Tuple = std::tuple<Ts...>;
	constexpr size_t N = sizeof...(Ts);

	if(first > last || last > N)
		ERROR("Invalid tuple '{}' print range? Requested [{}, {}>\n",
			::mnd::type_name<Tuple>(), first, last);

	os << '[';

	size_t i = 0;
	std::apply([&](const auto&... values) {
		([&] {
			if(i >= first && i < last) {
				if(i != first) os << ", ";
				os << values;
			}
			++i;
		}(), ...);
	}, tup);
	return os << ']';
}

/* Concatenates bunch of streamable arguments which can be lvalues, statics, etc. and returns an owned std::string. */
template<typename... Args>
std::string sstrcat(Args&&... args) {
	std::ostringstream oss{};
	(oss << ... << std::forward<Args>(args));
	return oss.str();
}

namespace literals {
inline constexpr fmt::rgb operator""_rgb(unsigned long long hex) {
	return fmt::rgb(static_cast<u32>(hex));
}
}

} // namespace mnd

#ifdef MND_EXPORT_LITERALS
using mnd::literals::operator""_rgb;
#endif
