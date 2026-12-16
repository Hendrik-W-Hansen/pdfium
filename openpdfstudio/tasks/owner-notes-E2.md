# Owner notes

Scope: E2.1-E2.6 in openpdfstudio/tasks/ (E2-overview.md), starting on the branch openpdfstudio/8206 (prepared as
E2-overview.md "Before /implement-tasks" describes), in support of openpdfstudio/tasks/E2-build-and-package.md,
openpdfstudio/README.md and C:\Projects\open-pdf-studio\tasks\roadmap.md ("Patched PDFium", epic 035).
Branch: openpdfstudio/8206

## Progress

| Task | Status | Commit | Review rounds |
|---|---|---|---|
| E2.1 | done | 1d5575ce4 | 1 |
| E2.2 | done | bda12c93c | 1 |
| E2.3 | in progress | | |
| E2.4 | pending | | |
| E2.5 | pending | | |
| E2.6 | pending | | |

<!-- One section per task. Entries start with [assumption], [ambiguity], [disagreement], [ruling], [open low] or [note]. -->

## Task E2.1

- [note] Where to start: this task's work is committed and pushed by the worker (D2). For this task, "uncommitted changes" means only uncommitted changes to files outside openpdfstudio/tasks/, or commits after the commit named in the line "E2.1 base:" of this section. The notes file and other files under openpdfstudio/tasks/ are not this task's work; with neither of those and no review files, go to step 1.
- [note] Before step 6 (commit): after git fetch origin, do not commit, and report STATUS: blocked, if git status --short lists anything outside openpdfstudio/tasks/, or git status --short -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md prints anything, or git rev-parse HEAD differs from git rev-parse origin/openpdfstudio/8206, or git log --format=%h <base>..HEAD -- . ':(exclude)openpdfstudio' ':(exclude).github' ':(exclude)CLAUDE.md' prints anything, with <base> from the line "E2.1 base:" of this section.
- [note] Review: this task's change is committed and pushed by the worker (D2). Review git diff <base>..HEAD and git log <base>..HEAD, with <base> from the line "E2.1 base:" in this section, against the task file, together with the run evidence in this section. The uncommitted changes are only the run's notes and task files. The build and tests of this task are its recorded GitHub Actions runs: verify them yourself with gh run view <id> -R Hendrik-W-Hansen/pdfium --json conclusion,headSha,jobs and the log greps of the task file (for E2.5 also gh release view openpdfstudio/161.0.8206.1 -R Hendrik-W-Hansen/pdfium and git ls-remote origin 'refs/tags/*'), and check that the headSha of each last green run is the reviewed HEAD, or, where the task file lets a fix go without a new run, that git diff --name-only <headSha> HEAD lists only the files it allows. Never start a workflow run, rerun one, or create, edit or delete a release or tag.
- [note] E2.1 base: bd06592cb
- [assumption] The "Before step 6" note says to stop if HEAD differs from origin/openpdfstudio/8206. At the start HEAD (bd06592cb) was two commits ahead of origin (7766fa74d), which the task file's Context says is expected (the first push takes them along), so I went on.
- [note] E2.1 green run: https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49788196353 (id 49788196353)
- [note] Run of build-one.yml on openpdfstudio/8206 at d3f41c86e378b1630c108ed54e953271b7f03312, inputs version=161.0.8206.1 target_os=linux target_cpu=x64; 2026-12-16T11:40:59Z to 2026-12-16T11:48:13Z, success
  Build / Build	success	2026-12-16T11:41:08Z	2026-12-16T11:48:13Z	7.1 min
  + PDFium_URL=https://github.com/Hendrik-W-Hansen/pdfium.git
  + gclient config --unmanaged https://github.com/Hendrik-W-Hansen/pdfium.git --custom-var checkout_configuration=minimal
  + gclient sync -r origin/openpdfstudio/8206 --no-history --shallow
  PDFium checked out at d3f41c86e378b1630c108ed54e953271b7f03312; the run is for openpdfstudio/8206 at d3f41c86e378b1630c108ed54e953271b7f03312
  + ./example /home/runner/work/pdfium/pdfium/openpdfstudio/build/pdfium/testing/resources/hello_world.pdf hello_world.ppm
  artifact pdfium-linux-x64: LICENSE, PDFiumConfig.cmake, VERSION, args.gn, include/ (fpdf*.h, cpp/, and fpdfview.h.orig left by the build patch, as in bblanchon's build), lib/libpdfium.so, licenses/ (20 files), revinfo.json
  VERSION: MAJOR=161 MINOR=0 BUILD=8206 PATCH=1
  lib/libpdfium.so: 8559488 bytes
  revinfo.json pdfium: {'url': 'https://github.com/Hendrik-W-Hansen/pdfium.git', 'rev': 'd3f41c86e378b1630c108ed54e953271b7f03312'}
  patch 8d22d401f is in the built commit
- [note] Copies: diff against bblanchon/pdfium-binaries e70c28b09 (committed blobs)
  Only in .../ours/openpdfstudio/build: README.md
  patches/win/resources.rc: 10c10
  <             VALUE "FileDescription",  "PDFium (compiled by github.com/bblanchon)"
  >             VALUE "FileDescription",  "PDFium (compiled by github.com/Hendrik-W-Hansen/pdfium)"
  steps/02-checkout.sh: 3c3
  < PDFium_URL='https://pdfium.googlesource.com/pdfium.git'
  > PDFium_URL=${PDFium_REPO_URL:-https://pdfium.googlesource.com/pdfium.git}
  git log bd06592cb..HEAD outside openpdfstudio, .github, CLAUDE.md: nothing
- [note] Step scripts in the index (git ls-files -s openpdfstudio/build/steps)
  100755 bd036cacd1e0e4f2ebe2428610e08572b836cb5d 0	openpdfstudio/build/steps/00-environment.sh
  100755 1175203cb5086e27d73743c542c3878ff3ffb567 0	openpdfstudio/build/steps/01-install.sh
  100755 82dcd7853da58236142c0598255e5c1e3927afd5 0	openpdfstudio/build/steps/02-checkout.sh
  100755 d873d143f96a63754c427e9aadd61f8bf19746db 0	openpdfstudio/build/steps/03-patch.sh
  100755 a7df4aef8790dc35fb5d503df0ed869b5077ee9b 0	openpdfstudio/build/steps/04-install-extras.sh
  100755 44ed951ddc1dbe07a380602fab8a4fa783679ad8 0	openpdfstudio/build/steps/05-configure.sh
  100755 bee5684929b5d06cdb54edcf9a6dec6db90a7afd 0	openpdfstudio/build/steps/06-build.sh
  100755 c705b2d6169c81099eb1cc410ffeff23a86ac6a6 0	openpdfstudio/build/steps/07-stage.sh
  100755 2883b1f69e418495a9ae700471673a23569977f7 0	openpdfstudio/build/steps/08-licenses.sh
  100755 9c5aa7188f0f29f6f86cd397a4bb16b24172a6fb 0	openpdfstudio/build/steps/09-test.sh
- [note] Only one run was needed; no failed runs. Commit d3f41c86e pushed to origin/openpdfstudio/8206.
- [note] Recorded, awaiting commit.

## Task E2.2

- E2.2 base: 1d5575ce4

- [note] Where to start: this task's work is committed and pushed by the worker (D2). For this task, "uncommitted changes" means only uncommitted changes to files outside openpdfstudio/tasks/, or commits after the commit named in the line "E2.2 base:" of this section. The notes file and other files under openpdfstudio/tasks/ are not this task's work; with neither of those and no review files, go to step 1.
- [note] Before step 6 (commit): after git fetch origin, do not commit, and report STATUS: blocked, if git status --short lists anything outside openpdfstudio/tasks/, or git status --short -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md prints anything, or git rev-parse HEAD differs from git rev-parse origin/openpdfstudio/8206, or git log --format=%h <base>..HEAD -- . ':(exclude)openpdfstudio' ':(exclude).github' ':(exclude)CLAUDE.md' prints anything, with <base> from the line "E2.2 base:" of this section.
- [note] Review: this task's change is committed and pushed by the worker (D2). Review git diff <base>..HEAD and git log <base>..HEAD, with <base> from the line "E2.2 base:" in this section, against the task file, together with the run evidence in this section. The uncommitted changes are only the run's notes and task files. The build and tests of this task are its recorded GitHub Actions runs: verify them yourself with gh run view <id> -R Hendrik-W-Hansen/pdfium --json conclusion,headSha,jobs and the log greps of the task file (for E2.5 also gh release view openpdfstudio/161.0.8206.1 -R Hendrik-W-Hansen/pdfium and git ls-remote origin 'refs/tags/*'), and check that the headSha of each last green run is the reviewed HEAD, or, where the task file lets a fix go without a new run, that git diff --name-only <headSha> HEAD lists only the files it allows. Never start a workflow run, rerun one, or create, edit or delete a release or tag.
- [note] Failed run https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49790336505 (head 232d306d2): Exports failed, "llvm-nm: error: ours/pdfium-linux-x64/lib/libpdfium.so: No such file or directory" (download-artifact with a pattern put the single artifact straight into ours/). Tc/Tw linux-x64 and Setup were green there. Fix commit 2471f3f24 (use ours/pdfium-<target> if it exists, else ours); run 2 of the same head (49790377793) was green but is superseded. Both runs repeated on the final HEAD.
- [note] E2.2 run 1 (ours and stock, linux-x64, artifacts of run 49788196353): https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49790611510 (id 49790611510), head 2471f3f2469161d3328b99809e0a47bdb25e6d93, 2026-12-16T11:54:57Z to 2026-12-16T11:55:29Z, success
  Exports success 11:55:00-11:55:16; Setup success 11:55:01-11:55:06; Tc/Tw linux-x64 success 11:55:09-11:55:28
  stock: test PDF 648 bytes, saved copy 857 bytes; Tc object width before 84.06, after 57.06; Tw object width before 65.40, after 60.40; fill colour after 255 0 0; FAIL, spacing lost; check_tc_tw linux-x64 stock: exit 1 (expected 1)
  ours: test PDF 648 bytes, saved copy 877 bytes; Tc width before 84.06, after 84.06; Tw width before 65.40, after 65.40; fill colour after 255 0 0; PASS, Tc and Tw kept; check_tc_tw linux-x64 ours: exit 0 (expected 0)
  exports linux-x64: ours 646, stock 646, same set
- [note] E2.2 run 2 (stock only, win-x64 and mac-arm64): https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49790652663 (id 49790652663), head 2471f3f2469161d3328b99809e0a47bdb25e6d93, 2026-12-16T11:55:10Z to 2026-12-16T11:55:52Z, success
  Setup success; Exports skipped; Tc/Tw mac-arm64 success 11:55:24-11:55:38; Tc/Tw win-x64 success 11:55:23-11:55:52
  check_tc_tw mac-arm64 stock: exit 1 (expected 1) (Tc 83.84 -> 56.84, Tw 65.18 -> 60.18, FAIL, spacing lost); check_tc_tw win-x64 stock: exit 1 (expected 1) (same widths)
  pdfium.dll file version stock: 161.0.8206.0 (expected 161.0.8206.0)
- [open low] F1: debug line `find "$OURS_DIR" -maxdepth 2 | head -n 20` left in the export comparison step; can fail with SIGPIPE under pipefail; remove in E2.3 (.github/workflows/check.yml)
- [note] Recorded, awaiting commit.

## Task E2.3

- E2.3 base: bda12c93c

- [note] Where to start: this task's work is committed and pushed by the worker (D2). For this task, "uncommitted changes" means only uncommitted changes to files outside openpdfstudio/tasks/, or commits after the commit named in the line "E2.3 base:" of this section. The notes file and other files under openpdfstudio/tasks/ are not this task's work; with neither of those and no review files, go to step 1.
- [note] Before step 6 (commit): after git fetch origin, do not commit, and report STATUS: blocked, if git status --short lists anything outside openpdfstudio/tasks/, or git status --short -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md prints anything, or git rev-parse HEAD differs from git rev-parse origin/openpdfstudio/8206, or git log --format=%h <base>..HEAD -- . ':(exclude)openpdfstudio' ':(exclude).github' ':(exclude)CLAUDE.md' prints anything, with <base> from the line "E2.3 base:" of this section.
- [note] Review: this task's change is committed and pushed by the worker (D2). Review git diff <base>..HEAD and git log <base>..HEAD, with <base> from the line "E2.3 base:" in this section, against the task file, together with the run evidence in this section. The uncommitted changes are only the run's notes and task files. The build and tests of this task are its recorded GitHub Actions runs: verify them yourself with gh run view <id> -R Hendrik-W-Hansen/pdfium --json conclusion,headSha,jobs and the log greps of the task file (for E2.5 also gh release view openpdfstudio/161.0.8206.1 -R Hendrik-W-Hansen/pdfium and git ls-remote origin 'refs/tags/*'), and check that the headSha of each last green run is the reviewed HEAD, or, where the task file lets a fix go without a new run, that git diff --name-only <headSha> HEAD lists only the files it allows. Never start a workflow run, rerun one, or create, edit or delete a release or tag.
- [note] E2.3 green run: https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49791515230 (id 49791515230)
- [note] Run of build-all.yml on openpdfstudio/8206 at 0f221578e41108b483f346f5d9c1e024bbfc8f62, input version=161.0.8206.1; 2026-12-16T12:00:16Z to 2026-12-16T12:14:39Z, 14.4 min, success
  Times: Windows x64 13.3 min, Linux x64 6.8 min, macOS ARM64 7.0 min (bblanchon 2026-12-09: 14.2, 8.6, 7.7); Check 0.8 min (longest Check job, Exports)
  Resolve	success	12:00:22Z	12:00:29Z	0.1 min
  macOS ARM64 / Build	success	12:00:32Z	12:07:33Z	7 min
  Linux x64 / Build	success	12:00:31Z	12:07:21Z	6.8 min
  Windows x64 / Build	success	12:00:31Z	12:13:48Z	13.3 min
  Check / Setup	success	12:13:51Z	12:13:57Z	0.1 min
  Check / Exports	success	12:13:51Z	12:14:38Z	0.8 min
  Check / Tc/Tw win-x64	success	12:13:59Z	12:14:36Z	0.6 min
  Check / Tc/Tw mac-arm64	success	12:14:01Z	12:14:19Z	0.3 min
  Check / Tc/Tw linux-x64	success	12:14:00Z	12:14:10Z	0.2 min
  Building Hendrik-W-Hansen/pdfium openpdfstudio/8206 at 0f221578e41108b483f346f5d9c1e024bbfc8f62 as 161.0.8206.1; stock: bblanchon/pdfium-binaries chromium/8206 (PDFium 161.0.8206.0)
  check_tc_tw win-x64 stock: exit 1 (expected 1) (Tc 83.84 -> 56.84, Tw 65.18 -> 60.18, FAIL, spacing lost)
  check_tc_tw win-x64 ours: exit 0 (expected 0) (Tc 83.84 -> 83.84, Tw 65.18 -> 65.18, PASS)
  check_tc_tw mac-arm64 stock: exit 1 (expected 1) (Tc 83.84 -> 56.84, Tw 65.18 -> 60.18, FAIL)
  check_tc_tw mac-arm64 ours: exit 0 (expected 0) (Tc 83.84 -> 83.84, Tw 65.18 -> 65.18, PASS)
  check_tc_tw linux-x64 stock: exit 1 (expected 1) (Tc 84.06 -> 57.06, Tw 65.40 -> 60.40, FAIL)
  check_tc_tw linux-x64 ours: exit 0 (expected 0) (Tc 84.06 -> 84.06, Tw 65.40 -> 65.40, PASS)
  pdfium.dll file version stock: 161.0.8206.0 (expected 161.0.8206.0)
  pdfium.dll file version ours: 161.0.8206.1 (expected 161.0.8206.1)
  exports win-x64: ours 471, stock 471, same set
  exports linux-x64: ours 646, stock 646, same set
  exports mac-arm64: ours 843, stock 843, same set
  Each of the three builds: + gclient config --unmanaged https://github.com/Hendrik-W-Hansen/pdfium.git --custom-var checkout_configuration=minimal; + gclient sync -r origin/openpdfstudio/8206 --no-history --shallow; PDFium checked out at 0f221578e41108b483f346f5d9c1e024bbfc8f62; the run is for openpdfstudio/8206 at 0f221578e41108b483f346f5d9c1e024bbfc8f62
  Local version info of the downloaded pdfium-win-x64 bin/pdfium.dll: FileVersion : 161.0.8206.1 / FileDescription : PDFium (compiled by github.com/Hendrik-W-Hansen/pdfium) / CompanyName : Google Inc.
  Artifacts: pdfium-win-x64 4226199, pdfium-mac-arm64 3905792, export-lists 23162, pdfium-linux-x64 4130944
- [note] E2.3 negative run (version 161.0.8206.0, expected to fail in Resolve): https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49794248099 (id 49794248099), head 0f221578e41108b483f346f5d9c1e024bbfc8f62, failure
  Resolve failure; macOS ARM64, Linux x64, Windows x64, Check skipped
  Resolve	Check the branch and the version	##[error]the version must be <major>.0.8206.<n> with n >= 1, not '161.0.8206.0'
- [note] Commits: 0f221578e is HEAD, pushed; commits f52b294d6 (check.yml debug line removed) and 0f221578e (build-all.yml). Only one green run was needed; no failed runs.
- [note] E2.2 F1 (debug find | head line in check.yml) fixed in this task: removed in a separate commit before the run; the green run's Exports job passed with it removed.
- [open low] F1: check_tc_tw lines in the E2.3 record carry an appended width summary, not strictly verbatim (openpdfstudio/tasks/owner-notes-E2.md)
- [note] Recorded, awaiting commit.

## Task E2.4

- [note] Where to start: this task's work is committed and pushed by the worker (D2). For this task, "uncommitted changes" means only uncommitted changes to files outside openpdfstudio/tasks/, or commits after the commit named in the line "E2.4 base:" of this section. The notes file and other files under openpdfstudio/tasks/ are not this task's work; with neither of those and no review files, go to step 1.
- [note] Before step 6 (commit): after git fetch origin, do not commit, and report STATUS: blocked, if git status --short lists anything outside openpdfstudio/tasks/, or git status --short -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md prints anything, or git rev-parse HEAD differs from git rev-parse origin/openpdfstudio/8206, or git log --format=%h <base>..HEAD -- . ':(exclude)openpdfstudio' ':(exclude).github' ':(exclude)CLAUDE.md' prints anything, with <base> from the line "E2.4 base:" of this section.
- [note] Review: this task's change is committed and pushed by the worker (D2). Review git diff <base>..HEAD and git log <base>..HEAD, with <base> from the line "E2.4 base:" in this section, against the task file, together with the run evidence in this section. The uncommitted changes are only the run's notes and task files. The build and tests of this task are its recorded GitHub Actions runs: verify them yourself with gh run view <id> -R Hendrik-W-Hansen/pdfium --json conclusion,headSha,jobs and the log greps of the task file (for E2.5 also gh release view openpdfstudio/161.0.8206.1 -R Hendrik-W-Hansen/pdfium and git ls-remote origin 'refs/tags/*'), and check that the headSha of each last green run is the reviewed HEAD, or, where the task file lets a fix go without a new run, that git diff --name-only <headSha> HEAD lists only the files it allows. Never start a workflow run, rerun one, or create, edit or delete a release or tag.
- [note] From the E2.1 review (observation, not a finding): the pdfium-linux-x64 artifact of run 49788196353 has include/fpdfview.h.orig, left by GNU patch because public_headers.patch applies with offsets on chromium/8206. It comes from the unchanged copied scripts (A15 forbids a workaround there); the package should leave it out.

## Task E2.5

- [note] Where to start: this task's work is committed and pushed by the worker (D2). For this task, "uncommitted changes" means only uncommitted changes to files outside openpdfstudio/tasks/, or commits after the commit named in the line "E2.5 base:" of this section. The notes file and other files under openpdfstudio/tasks/ are not this task's work; with neither of those and no review files, go to step 1.
- [note] Before step 6 (commit): after git fetch origin, do not commit, and report STATUS: blocked, if git status --short lists anything outside openpdfstudio/tasks/, or git status --short -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md prints anything, or git rev-parse HEAD differs from git rev-parse origin/openpdfstudio/8206, or git log --format=%h <base>..HEAD -- . ':(exclude)openpdfstudio' ':(exclude).github' ':(exclude)CLAUDE.md' prints anything, with <base> from the line "E2.5 base:" of this section.
- [note] Review: this task's change is committed and pushed by the worker (D2). Review git diff <base>..HEAD and git log <base>..HEAD, with <base> from the line "E2.5 base:" in this section, against the task file, together with the run evidence in this section. The uncommitted changes are only the run's notes and task files. The build and tests of this task are its recorded GitHub Actions runs: verify them yourself with gh run view <id> -R Hendrik-W-Hansen/pdfium --json conclusion,headSha,jobs and the log greps of the task file (for E2.5 also gh release view openpdfstudio/161.0.8206.1 -R Hendrik-W-Hansen/pdfium and git ls-remote origin 'refs/tags/*'), and check that the headSha of each last green run is the reviewed HEAD, or, where the task file lets a fix go without a new run, that git diff --name-only <headSha> HEAD lists only the files it allows. Never start a workflow run, rerun one, or create, edit or delete a release or tag.

## Task E2.6

- [note] Where to start: for this task, "uncommitted changes" means only changes to CLAUDE.md, openpdfstudio/README.md, openpdfstudio/updating.md or openpdfstudio/building.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with none of those four changed and no review files, go to step 1.
- [note] Before step 6 (commit): do not commit, and report STATUS: blocked, if git status --short lists any file outside openpdfstudio/ other than CLAUDE.md, or git status --short -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md openpdfstudio/patches.md openpdfstudio/build openpdfstudio/check openpdfstudio/package prints anything.
