#!/usr/bin/env bash
# Build simulasi C++ menjadi WebAssembly (satu file web/amr.js).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

EMXX="${EMXX:-em++}"

if ! command -v "$EMXX" >/dev/null 2>&1; then
    for env_script in \
        "${EMSDK_DIR:-}/emsdk_env.sh" \
        "$HOME/emsdk/emsdk_env.sh" \
        "/tmp/opencode/emsdk/emsdk_env.sh"; do
        if [ -f "$env_script" ]; then
            # shellcheck disable=SC1090
            source "$env_script" >/dev/null
            break
        fi
    done
fi

if ! command -v "$EMXX" >/dev/null 2>&1; then
    echo "em++ tidak ditemukan." >&2
    echo "Install Emscripten dulu, lalu set EMSDK_DIR atau pastikan em++ ada di PATH." >&2
    exit 1
fi

CORE_SRC=()
for f in src/*.cpp; do
    [ "$f" = "src/main.cpp" ] && continue
    CORE_SRC+=("$f")
done

"$EMXX" -std=c++17 -O2 -Wall -Wextra -Iinclude \
    "${CORE_SRC[@]}" web/simulasi_web.cpp web/bindings.cpp \
    -lembind \
    -o web/amr.js \
    -sMODULARIZE=1 \
    -sEXPORT_NAME=createAMR \
    -sSINGLE_FILE=1 \
    -sALLOW_MEMORY_GROWTH=1 \
    -sENVIRONMENT=web

echo "OK -> web/amr.js (WebAssembly sudah dibundel)"
echo "Buka web/index.html, atau jalankan: python3 -m http.server 8000 -d web"
