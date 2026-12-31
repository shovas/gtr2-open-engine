# PC writable-target open: no absence claim

The proposed checked physical open was stopped before any production change.
A normal `CreateFileW(OPEN_EXISTING)` follows a symbolic link: Microsoft's
[filesystem behavior documentation](https://learn.microsoft.com/en-us/windows/desktop/fileio/symbolic-link-effects-on-file-systems-functions)
describes opening the target when `FILE_FLAG_OPEN_REPARSE_POINT` is absent.
A missing-target result therefore does not establish that no directory entry
exists; dangling links and concurrent changes make it unsafe to treat that
result as permission to publish or replace. This is an inferred counterexample
from documented link semantics, not an executed Wine or Windows experiment.

Source review also found that the existing `map_w` writable overlay path
uses an unchecked fixed-buffer `snprintf`; a new checked operation must reject
truncation and empty paths rather than classify their results as absence. A
transient host fake of a tentative implementation exercised selected code
paths, but could not establish real reparse semantics; the tentative source
and test were removed and no durable test result or production API is claimed.

Before this can satisfy Card99d, establish validated no-follow handling of
all relevant path components and mapped-path bounds, or explicitly narrow a
new operation to reporting only the observed open error and prohibit its use
as an absence or publication guarantee. VFS resolution, races and no-replace
publication remain separate Card99c prerequisites. No game, Wine or original
installation was accessed.
