# Security policy

This is **Open-GTR2**, a modified version of Open-rFactor; the policy below is this repository's own, not upstream's.

> **Status (recorded 2026-12-15):** this repository is **private**, has **no releases and no tags**
> (tagging is shelved), and the GitHub features these flows depend on (Releases, private vulnerability
> reporting) are **not available until it publishes** — publication itself is blocked on the user's
> account steps (R8). Treat this file as the policy that *will* apply; nothing here may be attempted
> in the meantime, and no security contact exists yet.

## Supported versions

Only the newest release on this repository's
[Releases](https://github.com/shovas/gtr2-open-engine/releases) page is supported: a security fix comes as a new
release, and older ones are not patched. Built from the sources, the current `main` is what is supported; `VERSION`
names the engine version the port carries (`0.8.1`, inherited from Open-rFactor, so it is not this project's release
number).

## Reporting a vulnerability

Please do not report a security flaw in a public issue. Report it privately, with GitHub's private vulnerability
reporting: the repository's **Security** tab, then **Report a vulnerability**
(<https://github.com/shovas/gtr2-open-engine/security/advisories/new>).

If that button is not there, private vulnerability reporting is not enabled yet: open an issue asking for a private
channel and put **no** detail of the flaw in it.

Say in the report:

- the version (the first line of `run\log.txt` beside `rfpc.exe`, `BUILD_INFO.txt` in the release, or the commit it
  was built from);
- what an attacker can do, and what they need for it: a crafted mod or archive, a multiplayer server or client, a
  file shared online, access to the machine;
- the steps to reproduce it, and a proof of concept if you have one (never a file of the game).

The report stays private between you and the reporter-handling side until a fixed version is out; please keep the
details private until then.

## Scope

In scope: `rfpc.exe` and the code in this repository, including the release packages
(`open-gtr2-win64*.zip`) and the tools under `tools/` and `scripts/`.

Out of scope: the game itself (GTR 2, rFactor 1), the player's own installation and mods, and the upstream
Open-rFactor launcher, whose sources are not published here — a flaw in those belongs to the Open-rFactor project
itself, whose repository has its own security policy.
