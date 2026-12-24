#pragma once

#include <mlibc/sysdep-signatures.hpp>

namespace mlibc {

struct GloopSysdepTags :
	LibcPanic,
	LibcLog,
	Isatty,
	Write,
	TcbSet,
	AnonAllocate,
	AnonFree,
	Seek,
	Exit,
	Close,
	FutexWake,
	FutexWait,
	Read,
	Open,
	Stat,
	VmMap,
	VmUnmap,
	ClockGet,
	Sleep,
	Waitpid
{};

template<typename Tag>
using Sysdeps = SysdepOf<GloopSysdepTags, Tag>;

struct SysdepTraits {
	static constexpr bool usesRtNetlink = false;
};

} // namespace mlibc
