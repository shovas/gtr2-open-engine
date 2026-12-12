#!/usr/bin/env sh
# SPDX-License-Identifier: MPL-2.0

set -eu

# Bootstrap local repo settings. Safe to rerun.
# Uses relative repo paths only.

ROOT_DIR=$(CDPATH='' cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT_DIR"

git config core.hooksPath .githooks

echo "bootstrap: set git core.hooksPath=.githooks"
echo "bootstrap: required local references (machine-local; see DEPENDENCIES.md):"
echo "  - ../Open-rFactor (expected Open-rFactor git checkout)"
echo "  - /home/agentshare (local shared resources; documented exception)"
echo "  - ../isimotor -> external mount (local shared ISI-motor asset library; documented exception)"
echo "bootstrap: most pertinent game folders (read-only, never commit assets):"
echo "  - ../isimotor/GTR2Steam"
echo "  - ../isimotor/RF1Vanilla"
echo "bootstrap: done"
