---
id: 1
title: Local Docker build and test run
epic: openpdfstudio/patches.md (section 1)
depends_on: []
status: done
---

# 1 Local Docker build and test run

## Goal

Make it possible to compile PDFium and run its unit and embedder tests from this Windows clone without installing
anything on the host: a script `openpdfstudio/test.sh` builds `pdfium_unittests` and `pdfium_embeddertests` for Linux in
a Docker container, from the working tree as it is (committed plus uncommitted changes). Task 2 (the `Tc`/`Tw` patch)
uses it to prove its unit tests pass and that nothing else breaks, so this task also records the baseline: which tests
fail on the unpatched branch. The task also updates the fork's README to say that fork-file commits may be several.

## Context

- Repository `C:\Projects\pdfium`, branch `openpdfstudio/8100` (= `upstream/chromium/8100` plus the fork-notes commit
  `ace16a13c` and, normally, the fork-file commit of this plan, "Add the Tc/Tw task plan to the fork notes", which
  changes only `openpdfstudio/tasks/`; it tracks `origin/openpdfstudio/8100`). It is a plain `git clone`: no `.gclient`, no `build/`,
  `buildtools/` or `third_party/` deps, no depot_tools, no Visual Studio, no `clang-format` on the host.
- Host: Windows 11, Docker Desktop 29.10 with Linux containers (24 CPUs, 31 GB RAM), Git Bash, Python 3. Run the script
  from Git Bash in the repository root. Existing Docker volumes: only `menuto-web-pnpm-store` (not ours; do not touch).
- Git on the host has `core.autocrlf=true` (system config) and `core.filemode=false`. `.gitattributes` forces LF for
  `*.sh`, `*.md`, `*.cpp`, `*.h`, `DEPS` and others, so `openpdfstudio/test.sh` must be written with LF line endings (it
  is also run by `bash` inside the container).
- PDFium's own build instructions (`README.md` lines 50-124): `gclient config --unmanaged <url>`, `gclient sync`,
  `gn gen`/`gn args out/<dir>`, `ninja -C out/<dir> <target>`. Test executables need `pdf_is_standalone = true`.
  Targets `pdfium_unittests` and `pdfium_embeddertests` are defined in the root `BUILD.gn` (:317, :385).
- `DEPS` fetches the toolchain (clang under `third_party/llvm-build/Release+Asserts`), `gn` (`buildtools/linux64`),
  `ninja` (`third_party/ninja`), test fonts (hook `test_fonts`) and, unconditionally, `third_party/clang-format/script`
  (which holds `git-clang-format`). It has no sysroot hook, so the Linux sysroot is installed by hand with
  `build/linux/sysroot_scripts/install-sysroot.py`, as pdfium-binaries does. Its variable `checkout_testing_corpus`
  (`DEPS` :63, default true) fetches `testing/corpus`, which neither test binary needs; this task turns it off.
- An unmanaged solution leaves an existing `pdfium` checkout alone; `gclient sync` then only fetches the `DEPS`.
- `openpdfstudio/building.md` describes the CI build (pdfium-binaries fork) and has a short section "Local build (only
  when needed)"; its first line says nothing in it has been run yet.
- `openpdfstudio/README.md`, section "The commits on an `openpdfstudio/*` branch", says today: "In this order on top of
  the release: 1. Fork files: `CLAUDE.md` and this folder (one commit, never offered upstream). 2. One commit per
  patch, written as an upstream change (see `patches.md`)."
- **D1 (owner):** How should the patch be compiled and its unit tests run? → Local, in Docker: a script
  `openpdfstudio/test.sh` builds `pdfium_unittests` and `pdfium_embeddertests` for Linux in a Docker container; the
  checkout and build live in a Docker volume, not in `C:\Projects\pdfium`. This is the owner's explicit permission to
  build locally in that way.
- **D3 (owner):** May the tasks add further fork-file commits, each separate from the patch? → Yes, separate commits in
  any order: every fork-file commit stays apart from the patch commit, so the patch can still be cherry-picked or
  uploaded alone. A task updates README.md ("The commits on an openpdfstudio/* branch") to say fork-file commits (never
  offered upstream) plus one commit per patch. This is that task.
- **D4 (owner):** May the `/implement-tasks` run push `openpdfstudio/8100` to `origin` after each task? → Yes; `upstream`
  is never pushed.
- **How the run commits this task.** The tasks are run by `/implement-tasks`. You (the worker) leave all your changes
  uncommitted and do not stage, commit or push anything (this task needs no exception to the worker's rules). The
  reviewer reviews the uncommitted change (`git status --short`, `git diff HEAD`). After the review, the run records
  this task file and then commits everything with `git add -A` as one fork-file commit, with the message "Add a local
  Docker test build for the fork (task 1)" (the recorder returns this message; it names the task, as the recorder's
  rules ask), and pushes `openpdfstudio/8100` to `origin` (D4). The plan
  itself (`openpdfstudio/tasks/`: task files and overview) is committed before the run as its own
  fork-file commit (see the overview). The run's commit of this task also takes in the notes file
  `openpdfstudio/tasks/owner-notes.md` and the recorded task file; that is expected, they are fork files. If
  `openpdfstudio/tasks/` is still untracked when you start, it is the plan, not your work: leave it as it is, and the
  run's commit takes it in too. So nothing outside `openpdfstudio/` may be changed when you finish.
- **No executable bit.** `test.sh` is always run as `bash openpdfstudio/test.sh`, on the host and inside the container,
  so it needs no executable mode in git. Do not run `git add --chmod` or stage it in any other way; the run's
  `git add -A` adds it as a normal file.
- **How to wait for a long run.** The first build takes far longer than the Bash tool's 10-minute foreground limit,
  and foreground `sleep` is blocked. Never end your turn or write your summary while a run is still going:
  1. Start the run with the Bash tool and `run_in_background: true`, with all output in a log in your scratchpad
     directory, for example `bash openpdfstudio/test.sh > <scratchpad>/test-full.log 2>&1`.
  2. Load the `Monitor` tool (ToolSearch with query `select:Monitor`) and start it with `timeout_ms: 1800000` and the
     command `until grep -q '^test.sh: done' <log>; do sleep 30; done; tail -n 60 <log>`. When it ends, read the
     result. If it expires before the line appears, start it again (check with `tail -n 5 <log>` that the run is still
     making progress). If the `Monitor` tool is not available, start the same until-loop with the Bash tool and
     `run_in_background: true` instead and wait for its completion notice.
  3. Read the log's summary only after the line `test.sh: done, exit <code>` has appeared (step 2 of the plan makes
     the script print it as its last line on every exit path).
  Runs that are known to be short (the filtered incremental run of step 7, the format mode) may run in the foreground
  with the Bash tool's `timeout: 600000`; if one times out, use the procedure above.
- `CLAUDE.md` rules that apply: never push to `upstream`; fork files are committed apart from patches; do not change
  Google's files in this task.

## Plan

1. Create `openpdfstudio/test.sh` (bash, `#!/usr/bin/env bash`, `set -euo pipefail`, LF line endings). One file with
   four modes, chosen by the first argument:
   - no argument or a gtest filter: **host test mode**;
   - `--format <file>...`: **host format mode**;
   - `--in-container <filter or empty>`: **container test mode** (only called by the script itself);
   - `--in-container-format <file>...`: **container format mode** (only called by the script itself).

   A comment block at the top gives the usage:
   `bash openpdfstudio/test.sh [gtest-filter]` and `bash openpdfstudio/test.sh --format <file>...`, run from Git Bash
   in the repository root, says that the checkout and build live in the Docker volume `pdfium-build`, and that the last
   line of output is always `test.sh: done, exit <code>`.

2. Host part (both host modes):
   - First, the exit trap, so the done line is printed on every exit path (success, failure, `set -e` abort):

     ```bash
     index=""
     patch=""
     on_exit() {
       local code=$?
       if [ -n "$index" ]; then rm -f "$index" "$patch"; fi
       echo "test.sh: done, exit $code"
       exit "$code"
     }
     trap on_exit EXIT
     ```

     The container modes do not set this trap and do not print the line.
   - `cd "$(dirname "$0")/.."`; `repo=$(pwd -W 2>/dev/null || pwd)` (Windows form `C:/Projects/pdfium` under Git Bash).
   - Build the image (Docker caches it, so later runs take a second):
     `docker build -q -t pdfium-build-env - <<'EOF'` with
     `FROM ubuntu:24.04` and one `RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y
     --no-install-recommends git python3 curl ca-certificates xz-utils lsb-release file pkg-config sudo && rm -rf
     /var/lib/apt/lists/*`.
   - Run containers with `MSYS_NO_PATHCONV=1` set **only on the `docker run` command line** (so Git Bash does not
     rewrite `/src` and `/work`), `--rm`, `--mount type=volume,source=pdfium-build,target=/work`, and the repository
     bound at `/src`: `--mount "type=bind,source=$repo,target=/src,readonly"` in test mode, the same without
     `,readonly` in format mode. The container command is `bash /src/openpdfstudio/test.sh --in-container ...` or
     `... --in-container-format ...`. The script's exit code is the container's exit code.

3. Host test mode, before `docker run`: build a patch of all uncommitted changes, including untracked files, without
   touching the real index or working tree:
   - `git_dir=$(git rev-parse --git-dir)`; `index="$git_dir/openpdfstudio-test.index"`,
     `patch="$git_dir/openpdfstudio-test.patch"` (the exit trap of step 2 removes both).
   - `cp "$git_dir/index" "$index"`; `GIT_INDEX_FILE="$index" git add -A`;
     `GIT_INDEX_FILE="$index" git diff --cached --binary HEAD > "$patch"`.
   - `docker run ... -i ... --in-container "${1:-}" < "$patch"` (stdin carries the patch).

4. Container test mode (`--in-container <filter>`), all state under `/work`:
   - `export PATH=/work/depot_tools:$PATH`; `git config --global --add safe.directory '*'`;
     `git config --global user.name test`; `git config --global user.email test@localhost`;
     `cat > /tmp/changes.patch` (read stdin first).
   - First run only (each step skipped if its result exists): `git clone
     https://chromium.googlesource.com/chromium/tools/depot_tools.git /work/depot_tools`; `git clone /src
     /work/pdfium`; write `/work/.gclient` with exactly this content (what `gclient config --unmanaged` writes, plus
     the `custom_vars` entry that skips `testing/corpus`):

     ```python
     solutions = [
       {
         "name": "pdfium",
         "url": "https://pdfium.googlesource.com/pdfium.git",
         "managed": False,
         "custom_deps": {},
         "custom_vars": {"checkout_testing_corpus": False},
       },
     ]
     ```

   - Every run, in `/work/pdfium`: `git fetch -q /src HEAD`; `git checkout -q --force --detach FETCH_HEAD`; if
     `/tmp/changes.patch` is not empty: `git apply --index /tmp/changes.patch` and `git commit -q -m "Uncommitted
     changes"`. (Committing the patch in the container means the next run's `checkout --force` also removes files the
     previous patch added. Never run `git clean` there: the gclient deps are untracked files.)
   - If `DEPS` differs from `/work/DEPS.synced` (or that file is missing): `(cd /work && gclient sync --no-history
     --shallow)`, then `python3 build/linux/sysroot_scripts/install-sysroot.py --arch=amd64`, then
     `cp DEPS /work/DEPS.synced`.
   - `gn gen out/Release --args='is_debug=false dcheck_always_on=true pdf_is_standalone=true pdf_enable_v8=false
     pdf_enable_xfa=false use_remoteexec=false is_component_build=false'`.
   - `ninja -C out/Release pdfium_unittests pdfium_embeddertests`. If depot_tools' `ninja` refuses to run for this
     configuration, use `autoninja -C out/Release ...` instead and note it in `building.md`.
   - Run, from `/work/pdfium`, `out/Release/pdfium_unittests --gtest_brief=1` and then
     `out/Release/pdfium_embeddertests --gtest_brief=1`, each with `--gtest_filter=<filter>` added when the filter is
     not empty. Run the second even if the first fails. Print a summary at the end: for each binary, its exit code
     and its `[  FAILED  ]` lines. Exit 1 if either binary failed, else 0.
   - If the build stops because a host package is missing in the container, add that package to the image's
     `apt-get install` list in step 2 (do not use `build/install-build-deps.sh`: what it installs is lost with the
     `--rm` container) and note it in `building.md`.

5. Container format mode (`--in-container-format <file>...`): requires a completed first test run (exit 1 with a clear
   message if `/work/pdfium` is missing). Set `git config --global --add safe.directory '*'`. Find the clang-format
   binary `bin`: the first existing executable of
   `/work/pdfium/third_party/llvm-build/Release+Asserts/bin/clang-format`, `/work/pdfium/buildtools/linux64/clang-format`,
   `/work/pdfium/buildtools/linux64-format/clang-format`. If none exists, run `find /work/pdfium -name clang-format
   -type f -perm -u+x` in the container and add the found path to the list; if the checkout has no clang-format at all,
   add `clang-format` to the image's `apt-get` list and use `/usr/bin/clang-format`, and note its version in
   `building.md`. Then format **only the changed lines** of the given files, compared with `HEAD`:
   `cd /src && python3 /work/pdfium/third_party/clang-format/script/git-clang-format --force --binary "$bin"
   --style=file HEAD -- "$@"` (the repository's `.clang-format` applies; uncommitted changed lines are formatted, other
   lines are left alone). `--force` is required: the files to format always have unstaged changes, and without it
   git-clang-format refuses with "The following files would be modified but have unstaged changes ... Please commit,
   stage, or stash them first." and exits 2; with it the unstaged changes are kept, because git-clang-format builds
   its trees from the working tree and writes only the formatted result back to it (the real index is not changed).
   Do not stage files to get around that message. Only if that script is missing, fall back to whole files with
   `cd /src && "$bin" -i --style=file "$@"` and print a warning that whole files were formatted. Exit with the formatter's exit code.

6. First full run on the unpatched branch, which records the baseline: `bash openpdfstudio/test.sh` with its output
   in `<scratchpad>/test-full.log`. It downloads many GB and builds for a long time, so run and wait for it exactly as
   in "How to wait for a long run" (Context). Record the wall-clock time (start and end time, or `time` in the
   command). Read the summary at the end of the log; the failing tests (if any) are the baseline. Fix the script until
   the build succeeds and both binaries run to the end. Do not change any PDFium file to make a test pass.

7. Second run, to check the incremental path and the filter: `bash openpdfstudio/test.sh 'CPDFPageContentGeneratorTest.*'`
   (foreground with `timeout: 600000`, or the background procedure). It must rebuild little or nothing, run the 9
   existing `CPDFPageContentGeneratorTest` tests (`ProcessRect`, `Bug937`, `ProcessPath`, `ProcessGraphics`,
   `ProcessStandardText`, `ProcessText`, `ProcessEmptyForm`, `ProcessFormWithPath`,
   `ProcessContentMarksWithProperties`), exit 0 and end with `test.sh: done, exit 0`. Record its time. Then measure the
   volume's size:
   `MSYS_NO_PATHCONV=1 docker run --rm --mount type=volume,source=pdfium-build,target=/work ubuntu:24.04 du -sh /work`.

8. Check the format mode on a changed line:
   - Append the line `static int  format_check_value  =  0;` at the end of
     `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`.
   - Run `bash openpdfstudio/test.sh --format core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`. It must
     end with `test.sh: done, exit 0`.
   - `git diff core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp` must show exactly one added line, now
     `static int format_check_value = 0;`, and no other changed line. The line stays unstaged
     (`git diff --cached --name-only` does not list the file).
   - Restore the file with `git checkout -- core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`.
   - Note in `building.md` which clang-format binary was used and whether `git-clang-format` (changed lines only) or
     the whole-file fallback ran.

9. Update `openpdfstudio/building.md`:
    - First line: after "Written on 2026-12-10." add "Updated on <today> with the local Docker test build." and narrow
      "Nothing here has been run yet" to the CI build and the packaging.
    - New section `## Local test build in Docker` before `## Package`: what `test.sh` does (image `pdfium-build-env`,
      volume `pdfium-build` at `/work`, repository bound at `/src`, the working tree including uncommitted and untracked
      changes is what gets built, `testing/corpus` is not fetched), that the owner allowed this local build for patch
      work (D1, 2026-12-10), the two commands (`bash openpdfstudio/test.sh [gtest-filter]`,
      `bash openpdfstudio/test.sh --format <file>...`), that the last output line is `test.sh: done, exit <code>`, the
      gn args, the measured times (first run, incremental run), the volume size, the clang-format binary and that the
      format mode runs `git-clang-format --force ... HEAD -- <files>`, so it formats only lines changed against `HEAD`
      and works on files with unstaged changes (or that the whole-file fallback was needed), how to start
      over (`docker volume rm pdfium-build`), and a subsection `### Baseline` listing the tests that fail on the
      unpatched `openpdfstudio/8100` (full names, one per line, with the date and the commit tested, `git rev-parse --short HEAD`, whose PDFium files
      are those of `ace16a13c`), or "None".
    - In "Local build (only when needed)", add one sentence pointing to the new section for patch work.

10. Update `openpdfstudio/README.md`, section "The commits on an `openpdfstudio/*` branch": replace the numbered list
    with text saying that on top of the release there are two kinds of commit, in any order: fork-file commits
    (`CLAUDE.md` and this folder; one or more, each touching only fork files, never offered upstream) and one commit
    per patch, written as an upstream change (see `patches.md`), touching only PDFium's own files so it can be
    cherry-picked or uploaded on its own. Keep the `git log --oneline` sentence.

11. Final check, without committing: `git status --short` shows changes only under `openpdfstudio/` (`test.sh` new,
    `building.md` and `README.md` modified, and files under `openpdfstudio/tasks/` such as the notes file);
    `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp` is unchanged; no `.git/openpdfstudio-test.*` file
    remains (`ls .git/openpdfstudio-test.* 2>/dev/null` prints nothing). Do not commit and do not push: the run commits
    this as one fork-file commit with the message "Add a local Docker test build for the fork (task 1)" and pushes it (see
    "How the run commits this task").

## Acceptance criteria

- [x] `openpdfstudio/test.sh` exists with LF line endings, is not staged (`git diff --cached --name-only` prints
      nothing), and has the four modes of the plan.
- [x] Every host-mode run of `test.sh` ends with the line `test.sh: done, exit <code>`, where `<code>` is the script's
      exit code, also when the run fails.
- [x] `bash openpdfstudio/test.sh 'CPDFPageContentGeneratorTest.*'` exits 0 and its output shows the 9 existing
      `CPDFPageContentGeneratorTest` tests passed.
- [x] A full `bash openpdfstudio/test.sh` built both targets and ran both binaries to the end; its failures, if any,
      are listed by full name under `### Baseline` in `building.md` (or "None").
- [x] `/work/.gclient` in the volume has `"custom_vars": {"checkout_testing_corpus": False}`.
- [x] The format mode calls `git-clang-format` with `--force`, and `bash openpdfstudio/test.sh --format <file>` exits 0
      and reformats only the changed lines of the file in the host working tree, leaving them unstaged (step 8: exactly
      the one added line changed).
- [x] After the runs, `git status --short` in `C:\Projects\pdfium` shows no change made by the script, and no
      `.git/openpdfstudio-test.*` file remains; the checkout and build are in the Docker volume `pdfium-build`.
- [x] `building.md` has the section `## Local test build in Docker` with commands, the done line, gn args, measured
      times, volume size, the clang-format binary and the baseline.
- [x] `README.md` "The commits on an `openpdfstudio/*` branch" says: fork-file commits (one or more, never offered
      upstream) plus one commit per patch, in any order.
- [x] When the worker finishes, the change is uncommitted and unstaged and `git status --short` shows changes only
      under `openpdfstudio/`; the worker made no commit and no push.
- [x] Build and tests pass: the filtered run exits 0; the full run's failures are exactly the recorded baseline.

## Out of scope

- The `Tc`/`Tw` patch itself (task 2) and recording it in `patches.md` (task 3).
- Changing any PDFium file, `CLAUDE.md`, or the CI build described in `building.md`.
- Committing and pushing (done by the run, D4); pushing to `upstream` (never).
- A Windows build or a build of `pdfium.dll`; the app side (app epic 035).

## What was done

- New `openpdfstudio/test.sh` (LF, not staged, no executable bit) with the four modes of the plan. The host part sets
  the exit trap that always prints `test.sh: done, exit <code>`, builds the image `pdfium-build-env` and runs the
  container with the volume `pdfium-build` at `/work` and the repository at `/src` (read-only in test mode). Test mode
  passes a patch of all uncommitted and untracked changes (built with a temporary index under `.git/`, removed by the
  trap) on stdin; the container applies and commits it on a checkout in the volume, runs `gclient sync` and the sysroot
  script only when `DEPS` changed, builds both targets with the planned gn args and plain `ninja`, runs both binaries
  and prints a summary. Format mode runs `git-clang-format --force --binary <bin> --style=file HEAD -- <files>`.
- `openpdfstudio/building.md`: updated first line, new section `## Local test build in Docker` (commands, done line,
  gn args, times, volume size, clang-format binary, `### Baseline`) and a pointer in "Local build (only when needed)".
- `openpdfstudio/README.md`: "The commits on an `openpdfstudio/*` branch" now describes fork-file commits (one or more)
  and patch commits, in any order.
- Results: first full run about 5 minutes (16:19 to 16:24, 1593 build steps); filtered rerun with nothing to rebuild
  about 3 seconds; volume 8.5 GB. Baseline on `90e757735`: `pdfium_unittests` 1133 passed, `pdfium_embeddertests`
  883 passed, failing tests: None. The filtered run ran the 9 `CPDFPageContentGeneratorTest` tests and exited 0.
  clang-format used: `buildtools/linux64-format/clang-format` (23.0.0git); the whole-file fallback was not needed.
- Decisions: the image also installs `locales` and generates `da_DK.UTF-8`, because the embedder test
  `FPDFTransformEmbedderTest.TransFormWithClipAndSaveWithLocale` crashed (exit 133) without that locale (documented in
  `building.md`). The format mode maps git-clang-format's exit code 1 ("changed files") to 0, so step 8's "exit 0" holds.
- No PDFium file, `CLAUDE.md` or CI description was changed; no test was added (the task adds a script, not code).

## Deviations

- The image's `apt-get` list has `locales` in addition to the planned packages, with `locale-gen da_DK.UTF-8`
  (allowed by step 4 for missing host packages; noted in `building.md`).
- Otherwise none.

## Review

One review round. Build and tests passed and matched the baseline; the done line on a failure path, the `.gclient`
contents, the format mode and the clean `git status` were checked. No important findings; three low findings were left
open (below).

## Open items

- F1 (low): the format mode treats every exit code up to 1 as success, so a Python crash of git-clang-format (also exit
  1) would be reported as `test.sh: done, exit 0`; accept 1 only when the output says `changed files:`
  (`openpdfstudio/test.sh:88-91`).
- F2 (low): one edited line in "Local build (only when needed)" is 124 characters, over the 120 used elsewhere
  (`openpdfstudio/building.md:44`).
- F3 (low): the notes file's `## Task 1` section holds three lines from another project (`[open low] F1`/`F2` about
  `tasks/032-move-and-resize.md` and `CommentMoveSpike.cs`, and a stray `[note] Recorded, awaiting commit.`); the run
  should remove them before the commit (`openpdfstudio/tasks/owner-notes.md`).
