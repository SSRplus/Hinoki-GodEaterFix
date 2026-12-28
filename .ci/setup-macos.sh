#!/usr/bin/env bash
set -euo pipefail

command -v ccache >/dev/null 2>&1 || brew install ccache
command -v create-dmg >/dev/null 2>&1 || brew install create-dmg
echo "$(brew --prefix ccache)/libexec" >> "$GITHUB_PATH"
ccache --set-config=compiler_check=content
