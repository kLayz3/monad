#pragma once

#include <chrono>
#include <string>
#include <vector>

#include "formatting.hxx"

struct TimePoint {
	std::chrono::high_resolution_clock::time_point t;
	std::string tag;
	
	auto timeNow() const { return std::chrono::high_resolution_clock::now(); }
	
	TimePoint() : t(timeNow()), tag("?") {};
	TimePoint(std::string s) : t(timeNow()), tag(s) {};
};

enum TimingVariant : u64 {
	kMINUTE = 1,
	kSECOND = 60,
	kMILLISECOND = 60'000,
	kMICROSECOND = 60'000'000,
};

template<TimingVariant E = kMILLISECOND>
void PrintElapsed(const TimePoint& end, const TimePoint& start) {
	using us = std::chrono::microseconds;
	using UT = std::underlying_type_t<TimingVariant>;

	static const char* mode[] = {"us", "ms", "sec", "min"};
	int mode_i = 0;
	double elapsed;
	if constexpr(E == kMINUTE) {
		elapsed = (std::chrono::duration_cast<us>(end.t - start.t).count()) * static_cast<double>(kMINUTE) / static_cast<UT>(kMICROSECOND);
		mode_i = 3;
	}
	else if constexpr(E == kSECOND) {
		elapsed = (std::chrono::duration_cast<us>(end.t - start.t).count()) * static_cast<double>(kSECOND) / static_cast<UT>(kMICROSECOND);
		if(elapsed > 60) {
			elapsed *= static_cast<double>(kMINUTE) / static_cast<UT>(kSECOND);
			mode_i = 3;
		} else
			mode_i = 2;
	}
	else if constexpr(E == kMILLISECOND) {
		elapsed = (std::chrono::duration_cast<us>(end.t - start.t).count()) * static_cast<double>(kMILLISECOND) / static_cast<UT>(kMICROSECOND);
		mode_i = 1;
	}
	else if constexpr(E == kMICROSECOND) {
		elapsed = (std::chrono::duration_cast<us>(end.t - start.t).count());
		mode_i = 0;
	}
	fmt::print("Elapsed time from {} to {}: {:.1f} {}\n",
		fmt::styled(start.tag, mnd::style::bold_cyan),
		fmt::styled(end.tag, mnd::style::bold_cyan),
		fmt::styled(elapsed, mnd::style::bold_yellow), mode[mode_i]);
}

template<TimingVariant E = kMILLISECOND>
void PrintElapsed(const std::vector<TimePoint>& v) {
	if(v.size() < 2) return;
	PrintElapsed<E>(v[v.size()-1], v[v.size() - 2]);
}

template<TimingVariant E = kMILLISECOND>
void PrintElapsed(std::vector<TimePoint>&& v) {
	if(v.size() < 2) return;
	fmt::print("Total execution time: ");
	PrintElapsed<E>(v.back(), v.front());
}


