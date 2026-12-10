#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" && pwd)"

INSTALL_DEPS=0
BUILD_GEMRB=1
BUILD_QT=1
RUN_VERIFY=0
CLEAN_BUILD=0

usage() {
    cat <<'EOF'
Usage: ./setup.sh [options]

Bootstrap and build GemRB + Chrome Tools Qt6 + local GemRB.cfg on this machine.

Options:
  --install-deps   Install missing system/Python dependencies automatically (apt/dnf/pacman)
  --gemrb-only     Only build GemRB (engine/build)
  --qt-only        Only build Chrome Tools Qt6 (tools/chrome_tools_qt/build)
  --clean          Remove existing build directories before configuring
  --verify         Run headless GemRB + Chrome Tools verification after building
  -h, --help       Show this help
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --install-deps) INSTALL_DEPS=1 ;;
        --gemrb-only) BUILD_GEMRB=1; BUILD_QT=0 ;;
        --qt-only) BUILD_GEMRB=0; BUILD_QT=1 ;;
        --clean) CLEAN_BUILD=1 ;;
        --verify) RUN_VERIFY=1 ;;
        -h|--help) usage; exit 0 ;;
        *) echo "Unknown option: $1" >&2; usage; exit 1 ;;
    esac
    shift
done

detect_pkg_mgr() {
    if command -v apt-get >/dev/null 2>&1; then
        echo "apt"
    elif command -v dnf >/dev/null 2>&1; then
        echo "dnf"
    elif command -v pacman >/dev/null 2>&1; then
        echo "pacman"
    else
        echo "unknown"
    fi
}

install_system_deps() {
    local mgr
    mgr="$(detect_pkg_mgr)"
    case "${mgr}" in
        apt)
            sudo apt-get update
            sudo apt-get install -y \
                build-essential cmake ninja-build pkg-config \
                qt6-base-dev \
                libsdl2-dev libsdl2-mixer-dev libpng-dev libfreetype-dev \
                libopenal-dev libvorbis-dev zlib1g-dev \
                python3 python3-dev python3-pil
            ;;
        dnf)
            sudo dnf install -y \
                gcc-c++ cmake ninja-build pkgconf-pkg-config \
                qt6-qtbase-devel \
                SDL2-devel SDL2_mixer-devel libpng-devel freetype-devel \
                openal-soft-devel libvorbis-devel zlib-devel \
                python3 python3-devel python3-pillow
            ;;
        pacman)
            sudo pacman -S --needed --noconfirm \
                base-devel cmake ninja pkgconf \
                qt6-base \
                sdl2 sdl2_mixer libpng freetype2 \
                openal libvorbis zlib \
                python python-pillow
            ;;
        *)
            echo "Unsupported package manager. Install CMake, Ninja/Make, C++17, Qt6, SDL2, SDL2_mixer, libpng, FreeType, OpenAL, Vorbis, zlib, Python3 dev headers, and Python Pillow manually." >&2
            exit 1
            ;;
    esac
}

if [[ "${INSTALL_DEPS}" == "1" ]]; then
    echo "Installing system and Python dependencies..."
    install_system_deps
fi

missing=()
for cmd in cmake c++ pkg-config python3; do
    if ! command -v "${cmd}" >/dev/null 2>&1; then
        missing+=("${cmd}")
    fi
done

if ! command -v ninja >/dev/null 2>&1 && ! command -v make >/dev/null 2>&1; then
    missing+=("ninja-or-make")
fi

if [[ "${BUILD_GEMRB}" == "1" ]]; then
    for pc in sdl2 SDL2_mixer libpng freetype2 openal vorbisfile zlib; do
        if command -v pkg-config >/dev/null 2>&1 && ! pkg-config --exists "${pc}"; then
            missing+=("pkg:${pc}")
        fi
    done
    if command -v python3 >/dev/null 2>&1; then
        py_inc="$(python3 - <<'PY' 2>/dev/null || true
import sysconfig
print(sysconfig.get_path("include") or "")
PY
)"
        if [[ -z "${py_inc}" || ! -f "${py_inc}/Python.h" ]]; then
            missing+=("python3-dev")
        fi
    fi
fi

if [[ "${BUILD_QT}" == "1" ]]; then
    if command -v pkg-config >/dev/null 2>&1 && ! pkg-config --exists Qt6Widgets; then
        if ! command -v qmake6 >/dev/null 2>&1 && [[ ! -d /usr/lib/x86_64-linux-gnu/cmake/Qt6 && ! -d /usr/lib/cmake/Qt6 && ! -d /usr/lib64/cmake/Qt6 ]]; then
            missing+=("Qt6")
        fi
    fi
fi

if command -v python3 >/dev/null 2>&1 && ! python3 -c "import PIL" >/dev/null 2>&1; then
    missing+=("python3-pillow")
fi

if [[ ${#missing[@]} -gt 0 ]]; then
    echo "Missing required dependencies: ${missing[*]}" >&2
    echo "" >&2
    echo "Install automatically on Ubuntu/Debian/Fedora/Arch with:" >&2
    echo "  ./setup.sh --install-deps" >&2
    echo "" >&2
    echo "Or on Ubuntu/Debian manually:" >&2
    echo "  sudo apt update && sudo apt install -y build-essential cmake ninja-build pkg-config qt6-base-dev libsdl2-dev libsdl2-mixer-dev libpng-dev libfreetype-dev libopenal-dev libvorbis-dev zlib1g-dev python3-dev python3-pil" >&2
    exit 1
fi

GEN_ARGS=()
if command -v ninja >/dev/null 2>&1; then
    GEN_ARGS=(-G Ninja)
fi

JOBS=4
if command -v nproc >/dev/null 2>&1; then
    JOBS="$(nproc)"
fi

if [[ "${BUILD_GEMRB}" == "1" ]]; then
    GEMRB_SRC="${ROOT_DIR}/engine/gemrb-src"
    GEMRB_BUILD="${ROOT_DIR}/engine/build"
    if [[ "${CLEAN_BUILD}" == "1" ]]; then
        rm -rf "${GEMRB_BUILD}"
    fi
    echo "Configuring GemRB in ${GEMRB_BUILD}..."
    cmake "${GEN_ARGS[@]}" -S "${GEMRB_SRC}" -B "${GEMRB_BUILD}" \
        -DCMAKE_BUILD_TYPE=RelWithDebInfo \
        -DSDL_BACKEND=SDL2 \
        -DUSE_PNG=ON \
        -DUSE_FREETYPE=ON \
        -DUSE_OPENAL=ON \
        -DUSE_SDLMIXER=ON \
        -DUSE_VORBIS=ON
    echo "Building GemRB (using ${JOBS} threads)..."
    cmake --build "${GEMRB_BUILD}" -j "${JOBS}"

    if [[ ! -x "${GEMRB_BUILD}/gemrb/gemrb" ]]; then
        echo "Error: GemRB binary failed to build at ${GEMRB_BUILD}/gemrb/gemrb" >&2
        exit 1
    fi
    if [[ ! -f "${GEMRB_BUILD}/gemrb/plugins/PNGImporter.so" ]]; then
        echo "Error: PNGImporter.so was not built! Ensure libpng-dev is installed so cursors and PNG assets load." >&2
        exit 1
    fi
fi

if [[ "${BUILD_QT}" == "1" ]]; then
    QT_SRC="${ROOT_DIR}/tools/chrome_tools_qt"
    QT_BUILD="${QT_SRC}/build"
    if [[ "${CLEAN_BUILD}" == "1" ]]; then
        rm -rf "${QT_BUILD}"
    fi
    echo "Configuring Chrome Tools Qt6 in ${QT_BUILD}..."
    cmake "${GEN_ARGS[@]}" -S "${QT_SRC}" -B "${QT_BUILD}" -DCMAKE_BUILD_TYPE=RelWithDebInfo
    echo "Building Chrome Tools Qt6 (using ${JOBS} threads)..."
    cmake --build "${QT_BUILD}" -j "${JOBS}"

    if [[ ! -x "${QT_BUILD}/chrome-tools-qt" ]]; then
        echo "Error: chrome-tools-qt binary failed to build at ${QT_BUILD}/chrome-tools-qt" >&2
        exit 1
    fi
fi

echo "Syncing local GemRB.cfg, runtime folders, and baseline cursor/engine files..."
PYTHONPATH="${ROOT_DIR}/tools" python3 -m cl_toolkit.project_mgr --sync-config

if [[ ! -f "${ROOT_DIR}/game/override/cursor00.png" ]]; then
    echo "Error: game/override/cursor00.png is missing even after syncing _engine_base!" >&2
    exit 1
fi

echo "Setup complete!"
echo "  GemRB binary:       ${ROOT_DIR}/engine/build/gemrb/gemrb"
echo "  Chrome Tools Qt6:   ${ROOT_DIR}/tools/chrome_tools_qt/build/chrome-tools-qt"
echo "  Runtime config:     ${ROOT_DIR}/GemRB.cfg"

if [[ "${RUN_VERIFY}" == "1" ]]; then
    echo "Running verification suite..."
    "${ROOT_DIR}/run_dev.sh" --verify
    "${ROOT_DIR}/chrome-tools" --no-sync --verify
fi
