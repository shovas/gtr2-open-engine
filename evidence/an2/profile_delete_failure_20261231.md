# Card101: profile deletion preflight

**Stopped before implementation.** Source review confirmed that profile
removal errors are ignored, and found a separate recursive traversal boundary
that must be resolved before claiming safe, complete deletion. No profile,
game installation, or production code was changed, and no game or Wine run
was performed for this preflight.

## Existing behavior and concrete boundary

- `game/profile.c:440–480` calls `plat_remove`, `plat_rmdir`,
  `plat_dir_open/read/close` without propagating their errors; the delete
  API returns success after finding a matching profile. The PC implementations
  `plat_pc_fs.c:462–473` return 0 for successful remove/rmdir and -1 for
  failure. The platform directory read returns 1 for an entry, 0 for end and
  -1 for an invalid handle (`plat_pc_fs.c:576–590`).
- `game/apps_input.c:353–369` closes the career, ignores
  `profile_delete`'s result and goes on to select another profile or the
  first-profile page. This is source evidence; no deletion failure was
  injected and no runtime UI result is claimed.
- The PC directory-listing implementation copies each
  `WIN32_FIND_DATAW.dwFileAttributes` through `stat_of`, but
  `PlatStat` exposes `is_dir`, size and times, discarding reparse-point
  information (`plat_pc_fs.c:434–453,495–530`, `game/plat.h:118–129`).
  The recursive remover recurses into every entry marked as a directory.
  It therefore cannot distinguish an ordinary directory from a directory
  junction or symlink on that interface. Whether any specific installed
  profile tree contains one was not checked or assumed.
- `list_into` also returns a successful listing after allocation failure
  breaks its loop and does not report a `FindNextFileW` error distinctly
  from end of enumeration. A successful list result or a later
  `profile_scan` omission cannot independently establish a complete,
  confined traversal. The recursive remover also intentionally skips all
  dot-prefixed entries, so a remaining hidden entry can prevent rmdir; that
  must be reported as failure rather than silently counted as success.
- Profile names in the list are up to 63 bytes while the app name buffer
  is 48 bytes, and `profile_find` selects the first case-insensitive
  matching stem. A safe UI delete needs the full actually opened path or an
  unambiguous identity check, including duplicate stems and long names.

## Next bounded prerequisite

Design and test a **physical, no-follow** deletion interface that reports
enumeration and removal failures, never traverses a Windows reparse-point
directory, and retains explicit partial-failure results. Use disposable
fixtures to test ordinary and empty directories, a junction/symlink to an
external sentinel, inaccessible or failed enumeration, failed remove,
depth/path limits and ownership/identity ambiguity. Also test UI failure
handling without treating an incomplete scan as proof that the active PLR
is absent. Scope and platform ownership need a separate plan because the
current common directory API has neither reparse status nor reliable
complete-enumeration reporting. Preserve the existing deletion policy
until that design is independently reviewed; do not claim recursive
deletion is atomic or confined.

## Independent handle-based design review

The existing PC interface has no reusable no-follow, handle-relative delete
primitive. Merely exposing the reparse flag and then recursing by pathname
would still leave ancestor and check-to-use swap risks. A candidate is to pin
a trusted root directory handle, open each validated child relative to its
held parent with no-follow semantics, query the opened handle, distinguish
complete enumeration from errors, and remove only inspected held handles.
Windows API linkage, handle-relative enumeration and disposition, sharing,
root and volume policy, Wine behavior and rename races remain unverified;
`FILE_FLAG_OPEN_REPARSE_POINT` on a full pathname protects only its final
component and is not by itself proof of ancestor confinement. A first useful
slice is a non-destructive inspection prototype with error-injection and
sentinel fixtures, before implementing any removal. Existing deletion remains
unchanged and is not claimed safe or fail-closed.

Microsoft's documented [`NtCreateFile`](https://learn.microsoft.com/en-us/windows/win32/api/winternl/nf-winternl-ntcreatefile)
contract supports a relative object name with a directory `RootDirectory` and
describes `FILE_OPEN_REPARSE_POINT` as opening the reparse point itself.
Its [`SetFileInformationByHandle`](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-setfileinformationbyhandle)
documentation says a deletion disposition needs DELETE access. These are
API facts, not proof that a proposed combination, root-acquisition policy,
enumeration strategy, concurrent-rename model or Wine implementation is safe.
