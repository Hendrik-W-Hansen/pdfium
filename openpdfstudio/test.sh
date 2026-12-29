#!/usr/bin/env bash
# Builds and runs PDFium's unit and embedder tests for Linux in a Docker container, from the working tree as it is
# (committed plus uncommitted and untracked changes). Nothing is installed on the host.
#
# Usage, run from Git Bash in the repository root:
#   bash openpdfstudio/test.sh [gtest-filter]       build pdfium_unittests and pdfium_embeddertests and run them
#   bash openpdfstudio/test.sh --format <file>...   format the lines of the files changed against HEAD (clang-format)
#
# The checkout and the build live in the Docker volume "pdfium-build" (mounted at /work), the repository is bound at
# /src. The last line of output is always "test.sh: done, exit <code>".
# When DEPS differs from the one last synced (another release), the run syncs and builds from a clean out/Release.
# The modes --in-container and --in-container-format are only called by this script itself.

set -euo pipefail

mode="${1:-}"

if [ "$mode" != "--in-container" ] && [ "$mode" != "--in-container-format" ]; then
  # Host part (host test mode and host format mode).
  index=""
  patch=""
  on_exit() {
    local code=$?
    if [ -n "$index" ]; then rm -f "$index" "$patch"; fi
    echo "test.sh: done, exit $code"
    exit "$code"
  }
  trap on_exit EXIT

  cd "$(dirname "$0")/.."
  repo=$(pwd -W 2>/dev/null || pwd)

  docker build -q -t pdfium-build-env - <<'DOCKERFILE'
FROM ubuntu:24.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends git python3 curl ca-certificates xz-utils lsb-release file pkg-config sudo locales && locale-gen da_DK.UTF-8 && rm -rf /var/lib/apt/lists/*
DOCKERFILE

  if [ "$mode" = "--format" ]; then
    shift
    MSYS_NO_PATHCONV=1 docker run --rm \
      --mount type=volume,source=pdfium-build,target=/work \
      --mount "type=bind,source=$repo,target=/src" \
      pdfium-build-env bash /src/openpdfstudio/test.sh --in-container-format "$@"
  else
    git_dir=$(git rev-parse --git-dir)
    index="$git_dir/openpdfstudio-test.index"
    patch="$git_dir/openpdfstudio-test.patch"
    cp "$git_dir/index" "$index"
    GIT_INDEX_FILE="$index" git add -A
    GIT_INDEX_FILE="$index" git diff --cached --binary HEAD > "$patch"
    MSYS_NO_PATHCONV=1 docker run --rm -i \
      --mount type=volume,source=pdfium-build,target=/work \
      --mount "type=bind,source=$repo,target=/src,readonly" \
      pdfium-build-env bash /src/openpdfstudio/test.sh --in-container "${1:-}" < "$patch"
  fi
  exit 0
fi

# From here on we are inside the container.
export PATH=/work/depot_tools:$PATH
git config --global --add safe.directory '*'

if [ "$mode" = "--in-container-format" ]; then
  shift
  if [ ! -d /work/pdfium ]; then
    echo "test.sh: no checkout in the volume yet; run 'bash openpdfstudio/test.sh' once first" >&2
    exit 1
  fi
  bin=""
  for candidate in \
    /work/pdfium/third_party/llvm-build/Release+Asserts/bin/clang-format \
    /work/pdfium/buildtools/linux64/clang-format \
    /work/pdfium/buildtools/linux64-format/clang-format; do
    if [ -x "$candidate" ]; then bin="$candidate"; break; fi
  done
  if [ -z "$bin" ]; then
    bin=$(find /work/pdfium -name clang-format -type f -perm -u+x 2>/dev/null | head -n 1)
  fi
  if [ -z "$bin" ]; then
    echo "test.sh: no clang-format binary found in the checkout" >&2
    exit 1
  fi
  echo "test.sh: using $bin"
  cd /src
  script=/work/pdfium/third_party/clang-format/script/git-clang-format
  if [ -f "$script" ]; then
    # --force: the files always have unstaged changes, which git-clang-format otherwise refuses.
    # It exits 1 when it changed lines and 2 on errors. An uncaught Python exception also exits 1, with a traceback
    # on stderr, so exit 1 counts as success only without one.
    rc=0
    err=$(mktemp)
    python3 "$script" --force --binary "$bin" --style=file HEAD -- "$@" 2>"$err" || rc=$?
    cat "$err" >&2
    if [ "$rc" -eq 1 ] && grep -q '^Traceback ' "$err"; then
      echo "test.sh: git-clang-format crashed" >&2
      rc=2
    fi
    rm -f "$err"
    if [ "$rc" -le 1 ]; then exit 0; fi
    exit "$rc"
  fi
  echo "test.sh: WARNING: git-clang-format is missing, formatting whole files" >&2
  exec "$bin" -i --style=file "$@"
fi

# Container test mode.
filter="${2:-}"
cat > /tmp/changes.patch
git config --global user.name test
git config --global user.email test@localhost

if [ ! -d /work/depot_tools ]; then
  git clone https://chromium.googlesource.com/chromium/tools/depot_tools.git /work/depot_tools
fi
if [ ! -d /work/pdfium ]; then
  git clone /src /work/pdfium
fi
if [ ! -f /work/.gclient ]; then
  cat > /work/.gclient <<'GCLIENT'
solutions = [
  {
    "name": "pdfium",
    "url": "https://pdfium.googlesource.com/pdfium.git",
    "managed": False,
    "custom_deps": {},
    "custom_vars": {"checkout_testing_corpus": False},
  },
]
GCLIENT
fi

cd /work/pdfium
git fetch -q /src HEAD
git checkout -q --force --detach FETCH_HEAD
if [ -s /tmp/changes.patch ]; then
  git apply --index /tmp/changes.patch
  git commit -q -m "Uncommitted changes"
fi

if ! cmp -s DEPS /work/DEPS.synced; then
  # Another release (or the first run): build from a clean out/Release, so no output of the previous release is
  # reused.
  echo "test.sh: DEPS changed, syncing and building from a clean out/Release"
  rm -rf out/Release
  (cd /work && gclient sync --no-history --shallow)
  python3 build/linux/sysroot_scripts/install-sysroot.py --arch=amd64
  cp DEPS /work/DEPS.synced
fi

gn gen out/Release --args='is_debug=false dcheck_always_on=true pdf_is_standalone=true pdf_enable_v8=false pdf_enable_xfa=false use_remoteexec=false is_component_build=false enable_rust=true'
ninja -C out/Release pdfium_unittests pdfium_embeddertests

args=(--gtest_brief=1)
if [ -n "$filter" ]; then args+=("--gtest_filter=$filter"); fi
rc_unit=0
rc_embed=0
set +e
out/Release/pdfium_unittests "${args[@]}" 2>&1 | tee /tmp/unit.log
rc_unit=${PIPESTATUS[0]}
out/Release/pdfium_embeddertests "${args[@]}" 2>&1 | tee /tmp/embed.log
rc_embed=${PIPESTATUS[0]}
set -e

echo
echo "===== Summary ====="
echo "pdfium_unittests exit $rc_unit"
grep -F '[  FAILED  ]' /tmp/unit.log || true
echo "pdfium_embeddertests exit $rc_embed"
grep -F '[  FAILED  ]' /tmp/embed.log || true
if [ "$rc_unit" -ne 0 ] || [ "$rc_embed" -ne 0 ]; then exit 1; fi
exit 0
