#pragma once

/* Small header to declare monad types and macros without tagging along the
 * entire header with it. Useful for small libs that do not wish to carry ROOT/boost dependency. */

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <string>

#include "primitives.hxx"

#if !defined(__has_include)
#	error "__has_include macro not defined by the standard compiler? Update the GCC/Clang/MSVC please!"
#endif

#if __cplusplus >= 202000L
#	include <span>
	namespace mnd {
		template<typename T>
		using span = std::span<T>;
	}
#elif __has_include("boost/beast/core/span.hpp")
#	include "boost/beast/core/span.hpp"
	namespace mnd {
		template<typename T>
		using span = boost::beast::span<T>;
	}
#else
#	error "Neither C++20 given, nor boost span library found. Cannot proceed."
#endif

namespace mnd {
enum class BinaryOpt : i32 { No = 0, Yes = 1 };

}

#if defined(__clang__) || defined(__GNUC__)
	#define MND_FORCE_INLINE inline __attribute__((always_inline))
	#define MND_NEVER_INLINE __attribute__((noinline))
#elif defined(_MSC_VER)
	#define MND_FORCE_INLINE __forceinline
	#define MND_NEVER_INLINE __declspec(noinline)
#else
	#define MND_FORCE_INLINE inline
	#define MND_NEVER_INLINE
#endif

#if defined(__GNUC__) || defined(__clang__)
	#define MND_LIKELY(expr)   __builtin_expect(static_cast<bool>(expr), 1)
	#define MND_UNLIKELY(expr) __builtin_expect(static_cast<bool>(expr), 0)
#else
	#define MND_LIKELY(expr)   (expr)
	#define MND_UNLIKELY(expr) (expr)
#endif

#define MND_EMPTY_MACRO(...)

