#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" && pwd)"
GEMRB_BIN="${ROOT_DIR}/engine/build/gemrb/gemrb"
PNG_PLUGIN="${ROOT_DIR}/engine/build/gemrb/plugins/PNGImporter.so"
CFG_FILE="${ROOT_DIR}/GemRB.cfg"

mkdir -p "${ROOT_DIR}/game/saves" "${ROOT_DIR}/game/cache"
find "${ROOT_DIR}/game/cache" -mindepth 1 -maxdepth 1 -type d -exec rm -rf {} + 2>/dev/null || true
rm -f "${ROOT_DIR}/game/cache/"*.png 2>/dev/null || true

if command -v python3 >/dev/null 2>&1; then
    PYTHONPATH="${ROOT_DIR}/tools" python3 -m cl_toolkit.project_mgr --sync-config >/dev/null
fi

if [[ ! -x "${GEMRB_BIN}" ]]; then
    echo "GemRB binary not found at ${GEMRB_BIN}" >&2
    echo "Run ./setup.sh to build GemRB and Chrome Tools on this machine." >&2
    exit 1
fi

if [[ ! -f "${PNG_PLUGIN}" ]]; then
    echo "GemRB PNGImporter plugin missing at ${PNG_PLUGIN} (cursors/UI PNGs require libpng)." >&2
    echo "Install libpng development headers and run ./setup.sh to rebuild GemRB." >&2
    exit 1
fi

MODE="${CL_LAUNCH_MODE:-}"
if [[ "${1:-}" == "--mode" && -n "${2:-}" ]]; then
    MODE="$2"
    shift 2
fi

case "${1:-}" in
  --rebuild-assets)
    python3 "${ROOT_DIR}/tools/build_dev_assets.py" --all-projects
    ;;
  --verify)
    TMP_CFG="$(mktemp /tmp/cl_verify_XXXXXX.cfg)"
    trap 'rm -f "${TMP_CFG}"' EXIT
    grep -v '^AudioDriver' "${CFG_FILE}" > "${TMP_CFG}"
    echo "AudioDriver = none" >> "${TMP_CFG}"
    echo "CapFPS = 60" >> "${TMP_CFG}"
    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy SDL_RENDER_DRIVER=software CL_AUTOTEST=1 "${GEMRB_BIN}" -c "${TMP_CFG}"
    ;;
  *)
    CL_LAUNCH_MODE="${MODE}" exec "${GEMRB_BIN}" -c "${CFG_FILE}" "$@"
    ;;
esac
