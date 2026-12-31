# Garage autoload migration: data-loss baseline and stop

The production `gal_migrate` calls removal of `rfvita_garage.ini` after a
failed destination write and also if no legacy row was converted. A private
host fixture linked actual `gal_load`/`gal_migrate`, injected a `write_text`
failure and intercepted `remove`: it recorded one failed write and one legacy
remove attempt (expected failing test exit 1). No real legacy or destination
file was touched. The independent rerun verified both the private bundle
manifest and the same result. The bundle is
`../open-gtr2-evidence/garage-migration-baseline.s6oudw4w/`; its manifest
SHA-256 is `b467843eb7a658c4e337a312707efae1f453c96692d177733e9a44246c29a195`.
The test uses `PHYS_HARNESS` and wrapped file functions, not a Windows runtime.

No production patch was made: `gal_load` treats a failed `read_file` as an
empty destination, but that API also returns failure for missing, empty,
oversized and unreadable files. Thus it cannot safely decide whether to
create or overwrite the destination. The GAL writer also reconstructs known
fields and can drop unrecognized fields or comments. In addition, source
removal can fail after a successful write, requiring an idempotent restart.
A safe complete migration needs a distinguishable physical read result,
no-overwrite publication for absent destinations, a lossless merge or explicit
preservation of unrecognized GAL data, and retry tests. None is established by
this baseline. No game or Wine was launched.

An independent source review narrowed the missing read contract: `plat_stat`
can include virtual archive entries and also collapses absence and errors;
PC read and write mappings may differ. Exclusive physical create can detect a
collision but would create an empty destination and may shadow a virtual
entry. The existing replace-rename is not a no-replace publication primitive.
Consequently neither `plat_stat` nor an exclusive reservation alone proves a
visible GAL is absent, and a destination-safe fix needs virtual-resolution-aware
absence plus no-replace publication. These are source deductions, not a runtime
filesystem experiment.
