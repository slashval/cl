#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GEMRB_BIN="${ROOT_DIR}/engine/build/gemrb/gemrb"
CFG_FILE="${ROOT_DIR}/GemRB.cfg"

mkdir -p "${ROOT_DIR}/game/saves" "${ROOT_DIR}/game/cache"
find "${ROOT_DIR}/game/cache" -mindepth 1 -maxdepth 1 -type d -exec rm -rf {} + 2>/dev/null || true
rm -f "${ROOT_DIR}/game/cache/"*.png 2>/dev/null || true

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
