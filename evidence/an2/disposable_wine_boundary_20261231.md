# Card107: disposable Wine boundary audit

**Result: no isolated Wine or game run is established.** The existing launcher,
reference prefix's drive links and shell-folder configuration, and metadata of
the writable test copy were inspected without running Wine, copying content, or
reading original-install content. The next useful check is a no-game synthetic
namespace boundary test with the actual proposed mount layout; Wine/GPU/X
compatibility and process cleanup remain separate prerequisites.

## Observed boundary

- `scripts/original_gtr2_launch.sh` accepts `--root` and `OPENGTR2_PREFIX`, but
  takes Wine from `$HOME/wine/bin/wine` and writes screenshots and logs under
  `${TMPDIR:-/tmp}/open-gtr2/evidence/al_refenv`. It runs from the supplied root,
  inherits ambient HOME/XDG, creates or selects a display, and may fetch/copy
  DXVK. It also recursively changes `UserData` permissions and edits Config.ini.
  It is not a confinement controller and must not be pointed at the source copy
  or original install for this experiment.
- The existing prefix's `dosdevices/c:` points to its own `drive_c`, while `z:`
  points to `/`. Several additional drive and device links target host mounts
  or devices. A naive prefix copy preserves links whose targets escape the copy;
  `z:` exposes whatever filesystem root the Wine process sees.
- The prefix `user.reg` identifies `Personal` as
  `C:\\users\\<account>\\Documents`, with AppData, Local AppData and Desktop
  under the same Windows user; User Shell Folders uses `%USERPROFILE%`. No
  symlinks were found by a depth-four listing under `drive_c/users` at audit
  time. This does not prove all registry or application paths are contained.
  `docs/GTR2_WINE_SETUP.md` §3–4 records that the **existing** reference setup
  read root Config.ini and had no Documents/GTR2 folder; the mechanism and a
  copied-prefix result remain unverified.
- A read-only metadata walk of the writable test copy, without following links,
  found 3,999 regular files and 229 directories, zero symlinks, zero files with
  link count above one, and no other node types. This is a time-specific
  snapshot, not proof against later changes or concurrent mutation. No file
  contents or original-install files were read in this audit.
- `scripts/gtr2_env_setup.sh` expects `$HOME/wine`, a configured prefix and
  process audio setup; its documented `~/.asoundrc` null device depends on HOME.
  Private HOME/XDG/TMP settings, Wine's device access, X display and Vulkan/DXVK
  discovery all require explicit provision and verification. No resource list
  here establishes a sufficient or safe set of mounts.

## Bounded no-game follow-up

First revise the mission explicitly if it permits making a **private copy of
an existing prefix**; Card105 currently disallows a new prefix. Before copying
anything, build and independently review a launcher that accepts explicit Wine,
root, prefix, display, HOME, XDG, TMP and evidence paths, and fails closed if
any resolve outside its private stage. It must not invoke the setup script's
fetch/install or chmod operations against source paths.

For the immediate no-copy/no-Wine check, create secure disposable directories
containing synthetic source, stage, private HOME and fake prefix drive links.
Under a reviewed `bwrap` mount namespace, expose the synthetic source read-only,
private stage/HOME writable, and bind only named test resources; do not expose
original or writable test-copy paths. Inside, test that root and `z:`-equivalent
resolution cannot reach host sentinel paths, a source write is denied, a stage
write succeeds, and that synthetic escaping links are rejected or resolve only
within the namespace. Check device/inode identity and sentinel bytes before and
after on the host; capture argv, mount layout, exit status and owned-process
cleanup. Stop if user namespaces or any guard fail. Card106 already establishes
basic read-only/writable binds; this follow-up must test the **specific proposed
layout and escaping links**, not repeat the same basic canary.

Only after that check and fresh source revalidation should a separate plan cover
O_NOATIME source reads, independent inodes, full staged-content and prefix
verification, a contained non-game Wine helper, then X/GPU/audio provisioning.
Passing the synthetic check does not authorize any of those steps. A no-follow
source inventory, private filesystems, exact prefix/helper ownership, timeout
recovery, and a durable recovery marker remain mandatory; refuse a launch when
any is unresolved. Avoid copying prefix host-device links or assuming a copied
registry targets private paths. No claim is made about original GTR2 behavior or
native Windows.
