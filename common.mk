# Optionally include this file into your main Makefile

CXXFLAGS += -DPOOL_MAX_THREADS_=$(shell nproc) \
            -DPROG_PATH=\"$(shell pwd -P)\" \
			-Wall -Wextra

# Logic to accept both build= and BUILD= as build-type variable..
ifneq ($(origin build),undefined)
  ifneq ($(origin BUILD),undefined)
    ifneq ($(BUILD),$(build))
      $(error Conflicting BUILD='$(BUILD)' and build='$(build)')
    endif
  endif
  BUILD ?= $(build)
endif

BUILD ?= release

ifeq ($(BUILD),full-debug)
  CXXFLAGS += -ggdb -g -O0 -fno-omit-frame-pointer -fno-inline \
    -fsanitize=undefined,address \
    -DBOOST_STACKTRACE_USE_ADDR2LINE \
    -DMND_FULL_DEBUG_ENABLED \
    -DMND_DEBUG_ENABLED \

  LDFLAGS += -fsanitize=undefined,address

  export ASAN_OPTIONS=detect_leaks=1,strict_string_checks=1,alloc_dealloc_mismatch=1
  export MALLOC_CHECK_=3
  export GLIBC_TUNABLES=glibc.malloc.tcache_count=0

else ifeq ($(BUILD),debug)
  CXXFLAGS += -O3 -march=native
  CXXFLAGS += -DMND_DEBUG_ENABLED

else ifeq ($(BUILD),release)
  CXXFLAGS += -O3 -march=native
  CXXFLAGS += -DNDEBUG

else
  $(error Unknown BUILD variable: $(BUILD) => Must be release|debug|full-debug)

endif

MONAD_DIR := $(patsubst %/,%,$(dir $(abspath $(lastword $(MAKEFILE_LIST)))))
MND_INCLUDE_DIR := $(MONAD_DIR)/indicators/include

CXXFLAGS += -I$(MND_INCLUDE_DIR)

# MONAD defines in its namespace ostream& operator<< overloads for all STL containers.
# The following define marks the mnd::operator<< eligible for unqualified lookup.
# NOTE: if you use a specialized library or self-roll some of the overloads, then compiler *will*
# complain, as it won't be able to unambiguously resolve it.

CXXFLAGS += -DMND_EXPORT_OSTREAM_G_NAMESPACE

.PHONY: info
info:
	@printf '%s\n' \
			'Usage: make build=release|debug|full-debug' \
			'       Uppercase BUILD= also accepted.' \
			'' \
			'release     Optimized (-O3 -march=native), assertions disabled.' \
			'debug       Optimized (-O3 -march=native), assertions and MONAD-specific debug code enabled.' \
			'full-debug  Unoptimized (-O0), debug symbols, ASan and UBSan enabled. Very slow runtime.'
