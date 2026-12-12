/* SPDX-License-Identifier: MPL-2.0 */
/* Copyright (c) 2026 retromodding90 and the Open-rFactor contributors */
#pragma once

/* What the SDK 7.1 headers this MSVC build compiles against (scripts/build_pc_msvc_full.sh) do not
   have, included after <windows.h> where their own declarations would come from. A newer SDK keeps
   its own definitions: the two constants are behind #ifndef, and the one API is not shadowed - the
   three call sites use orf_thread_stack_limits() by name instead. */

#ifndef UNW_FLAG_NHANDLER
#define UNW_FLAG_NHANDLER 0x0u                  /* winnt.h: RtlVirtualUnwind's Flags, no handler */
#endif
#ifndef LOAD_LIBRARY_SEARCH_SYSTEM32
#define LOAD_LIBRARY_SEARCH_SYSTEM32 0x00000800u /* Windows 8+: a system DLL searched by its full name */
#endif

/* The current thread's stack bounds, as GetCurrentThreadStackLimits (Windows 8+) gives them: the base
   of the reservation and the end of the committed region this frame sits in - the committed region
   starts at the top of the reservation, so the two are the API's LowLimit and HighLimit. VirtualQuery
   is what the API is built on and exists on every SDK. */
static void orf_thread_stack_limits(ULONG_PTR *low, ULONG_PTR *high) {
    MEMORY_BASIC_INFORMATION mbi;
    char here = 0; /* this frame's address: what the region is asked for (its value never read) */
    if (VirtualQuery(&here, &mbi, sizeof(mbi)) == sizeof(mbi)) {
        *low = (ULONG_PTR)mbi.AllocationBase;
        *high = (ULONG_PTR)((char *)mbi.BaseAddress + mbi.RegionSize);
    } else {
        *low = 0;
        *high = ~(ULONG_PTR)0;
    }
}
