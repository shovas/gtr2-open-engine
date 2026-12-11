/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The last line of a run that ends badly (docs/MISSION.md N5): an unhandled exception ends log.txt where it is, with
 * nothing to say why - the first native Windows run (2026-12-11) stopped mid-file. The filter appends two lines to
 * run/log.txt using the Win32 file API alone (no CRT stream, no malloc, no locks: the heap or the file layer may be
 * what broke), then hands the exception to the filter that was installed before it, or back to Windows.
 * Installed by pc_fatal_install() at the very start of plat_start(), before anything of the port runs.
 * Its own test: platforms/pc/tests/fatal_test.c (compile the file with a stub plat_port_dir and crash on purpose).
 */
#include "plat.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>

static LONG (WINAPI *g_prev_filter)(EXCEPTION_POINTERS *);

static const struct {
    DWORD code;
    const char *what;
} g_known[] = {
    {0xC0000005u, "access violation"},        {0xC0000094u, "integer divide by zero"},
    {0xC0000095u, "integer overflow"},        {0xC000008Cu, "array bounds exceeded"},
    {0xC00000FDu, "stack overflow"},          {0xC0000374u, "heap corruption"},
    {0xC0000008u, "invalid handle"},          {0xC000001Du, "illegal instruction"},
    {0xC0000409u, "stack buffer overrun"},    {0xE06D7363u, "C++ exception"},
    {0x40000015u, "fail fast"},
};

static LONG WINAPI fatal_filter(EXCEPTION_POINTERS *xp) {
    const EXCEPTION_RECORD *e = xp ? xp->ExceptionRecord : 0;
    DWORD code = e ? e->ExceptionCode : 0;
    const char *dir = plat_port_dir();
    const char *what = "unknown exception";
    char path[768], line[512], fault[96];
    wchar_t wide[768];   /* the W APIs want UTF-16: a char[] here would be read as one */
    HANDLE h;
    DWORD n, written;
    size_t i;
    int len;

    for (i = 0; i < sizeof(g_known) / sizeof(g_known[0]); i++)
        if (g_known[i].code == code) { what = g_known[i].what; break; }
    fault[0] = 0;
    if (code == 0xC0000005u && e && e->NumberParameters >= 2)
        snprintf(fault, sizeof(fault), ", %s 0x%llX", e->ExceptionInformation[0] ? "writing" : "reading",
                 (unsigned long long)e->ExceptionInformation[1]);
    if (dir && dir[0])
        snprintf(path, sizeof(path), "%s/log.txt", dir);
    else
        snprintf(path, sizeof(path), "log.txt");
    n = MultiByteToWideChar(CP_UTF8, 0, path, -1, wide, (int)(sizeof(wide) / sizeof(wide[0])));
    if (n <= 0) goto chain;
    h = CreateFileW(wide, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE) goto chain;
    len = snprintf(line, sizeof(line),
                   "FATAL: unhandled exception 0x%08lX (%s) at 0x%p%s\r\n"
                   "FATAL: the log stops here - the lines above are what led to it\r\n",
                   (unsigned long)code, what, e ? (const void *)e->ExceptionAddress : (const void *)0, fault);
    if (len > 0) WriteFile(h, line, (DWORD)len, &written, 0);
    CloseHandle(h);
chain:
    if (g_prev_filter) return g_prev_filter(xp);
    return EXCEPTION_CONTINUE_SEARCH;
}

void pc_fatal_install(void) {
    g_prev_filter = SetUnhandledExceptionFilter(fatal_filter);
}
