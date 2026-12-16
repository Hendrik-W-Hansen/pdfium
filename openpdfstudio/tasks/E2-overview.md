# E2: build the patched PDFium and package it for NuGet — task overview

Source: `openpdfstudio/tasks/E2-build-and-package.md` (epic E2, rewritten 2026-12-14 for a build in this repository).
Planned on 2026-12-14, in support of `openpdfstudio/README.md` and `C:\Projects\open-pdf-studio\tasks\roadmap.md`
("Patched PDFium", epic 035).
Context files: `C:\Projects\pdfium\CLAUDE.md`, `openpdfstudio/README.md`, `openpdfstudio/patches.md`,
`openpdfstudio/updating.md`, `openpdfstudio/building.md`, `openpdfstudio/tasks/E1-move-patch-to-8206.md`,
`openpdfstudio/tasks/E1-overview.md` (precedent for this file), `C:\Projects\open-pdf-studio\tasks\roadmap.md`,
`C:\Projects\open-pdf-studio\OpenPdfStudio.Core\OpenPdfStudio.Core.csproj`, and
[bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) `master` at `e70c28b09` (2026-12-13), read
with `gh api`, not cloned.

The epic's own decisions are called **epic D1-D5** here, and its three unnumbered ones **epic, archives**, **epic,
check PDF** and **epic, runs**; the planning decisions are **D1-D3**.

State on 2026-12-14: E1 is done; `openpdfstudio/8206` is pushed and equal to `origin` at `7766fa74d`, with the patch
commit `8d22d401f`; every other commit since `upstream/chromium/8206` (`9469fd74d`) touches only fork files. The epic
file was rewritten in the working tree and is not committed yet. On GitHub, `Hendrik-W-Hansen/pdfium` is public, not a
fork, has the default branch `openpdfstudio/8100` (`5d1ee34f2`, never pushed again), no workflows, tags or releases;
Actions are enabled with all actions allowed and a default `GITHUB_TOKEN` permission of `read`. `gh` is logged in with
admin rights and the scopes `gist, read:org, repo, workflow`; git pushes go through Git Credential Manager. There is no
fork of pdfium-binaries and none is wanted (epic D5).

## Tasks

| ID | Title | Depends on | Goal in one line |
|---|---|---|---|
| E2.1 | [Copy the build files and build linux-x64 from this repository](E2.1-linux-build.md) | — | Risks first: bblanchon's steps, build patches and example from `e70c28b09` as fork files in `openpdfstudio/build/` (two changed lines: checkout URL, D3 file description), `build.yml` and `build-one.yml`, `.github/` named as fork files, and one green "Build one" run for `linux-x64` checked out from GitHub, with its time |
| E2.2 | [Tc/Tw check and export comparison](E2.2-tc-tw-check.md) | E2.1 | `check_tc_tw.c` (its own PDF in memory) and `check.yml`: ours passes and stock fails on E2.1's linux-x64 binary, exports equal stock; stock fails on win-x64 and mac-arm64 and has file version `161.0.8206.0`, so MSVC and Apple clang compile it before the long run |
| E2.3 | [Build and check all three targets](E2.3-three-targets.md) | E2.1, E2.2 | `build-all.yml` (`resolve`, three builds, check) and one green run of `161.0.8206.1`: check passes on all three and fails on stock, exports equal, our `pdfium.dll` file version `161.0.8206.1`, times per target; no package, no release |
| E2.4 | [Pack OpenPdfStudio.PDFium 161.0.8206.1 and write the release job](E2.4-package.md) | E2.3 | Nuspec, package README and `_._`; `pack` and `release` jobs (release only with `release=true`, not run here); run A without release: package listing, licence union, no pack warnings, file version, test restore in a throwaway project |
| E2.5 | [Publish the release openpdfstudio/161.0.8206.1](E2.5-release.md) | E2.4 | After E2.4's review, run B with `release=true` from a commit whose files equal run A's (only `openpdfstudio/tasks/` differs); the release checked from outside: assets, `sha256sum -c`, notes (commit, base, patch `8d22d401f`), tag, package layout, file version, test restore from the release |
| E2.6 | [Record the build and hand over to app epic 035](E2.6-record-build.md) | E2.5 | `building.md` rewritten ("Build in GitHub Actions", "Checks", "Release and package", "The next build", "Use in the app" as the hand-over), every number from the notes file; `README.md`, `updating.md` and `CLAUDE.md` agree |

Order: E2.1 tests the epic's first two risks (`gclient` against this repository at our commit, and a first full build
here) on the cheapest target before anything else is written, as the owner asked: the one-target `linux-x64` run comes
before the three-target workflow. E2.2 proves the check on E2.1's binary and compiles it with all three compilers
against the stock binaries, so E2.3's long run is the first that builds Windows and macOS. E2.4 settles the third risk,
the package layout, by a test restore before anything is published. E2.5 is a task of its own because a published `.1`
cannot be redone and the `/implement-tasks` reviewer sees a task only after its runs. E2.6 records measured results
only.

What proves each task done (all written under `## Task E2.<n>` of the notes file `owner-notes-E2.md`):

- E2.1: the run URL and id, conclusion `success` and job time; the log lines
  `+ PDFium_URL=https://github.com/Hendrik-W-Hansen/pdfium.git`,
  `+ gclient config --unmanaged https://github.com/Hendrik-W-Hansen/pdfium.git ...`,
  `+ gclient sync -r origin/openpdfstudio/8206 --no-history --shallow` and `PDFium checked out at <headSha>`; the
  example run on `hello_world.pdf`; the `pdfium-linux-x64` artifact listing (`lib/libpdfium.so`, `licenses/`,
  `VERSION` with `PATCH=1`, `revinfo.json` naming this repository at the run's `headSha`); the `diff` of the committed
  copies against bblanchon's `e70c28b09` showing only the two changed lines and our README; the ten step scripts at
  mode `100755`.
- E2.2: two run URLs; `check_tc_tw linux-x64 stock: exit 1 (expected 1)` with widths, `... ours: exit 0 (expected 0)`,
  `exports linux-x64: ours <n>, stock <n>, same set`; the stock-only run: win-x64 and mac-arm64 stock exit 1 and stock
  `pdfium.dll` file version `161.0.8206.0`.
- E2.3: the run URL; minutes per target and for the run; the three check pairs, three `same set` export lines and
  `pdfium.dll file version ours: 161.0.8206.1`; PowerShell reading `161.0.8206.1` and our file description from the
  downloaded `pdfium-win-x64`; artifact names and sizes; the negative run with version `161.0.8206.0` (`Resolve` fails
  with the version message, no build job runs) and its URL; no release.
- E2.4: run A's URL and times (`Release` skipped); `Successfully created package`; `0` NU warnings; `unzip -l` of the
  package; the licence diff (package = union of the three builds) empty; file version; the test restore output (three
  runtimes in `bin`, file version `161.0.8206.1` in `bin` and in the `win-x64` publish, `pdfium loaded`, own packages
  folder, user cache count `0`); no release and no tag.
- E2.5: run B's URL and times; the release URL, tag -> commit, not draft or prerelease; the five assets with sizes;
  `sha256sum -c` all `OK`; the release body; package entries = run A's; licences = union of the archives; file
  version; the test restore from the release; exactly one release and one tag.
- E2.6: the `awk` line-length check; the numbers match the notes; `git status` lists only the four notes files and the
  run's task files.

## Who does what

1. **The owner, by hand: nothing is planned.** One fallback only: if E2.1's first push of `.github/workflows/` is
   refused for a missing workflow permission (git prints "refusing to allow ... to create or update workflow"), E2.1
   stops as blocked at its step 10 (the push), before any run. The owner then runs, in Git Bash,
   `gh auth setup-git` (git then pushes with gh's token, which has the `workflow` scope) and resumes the run;
   E2.1 continues at step 10. Nothing else waits for the owner, except a task that reports `STATUS: blocked` on one of
   the epic's risks (a checkout or build that fails, our binary failing the check, export lists that differ): those
   are the owner's to decide.
2. **Claude in the planning session (D1),** after the plan is reviewed and `/plan-tasks` has deleted its working dir
   `openpdfstudio/tasks/.planning-E2/`: makes `openpdfstudio/8206` the GitHub default branch, commits the epic rewrite
   and then the plan. Exact steps below ("Before `/implement-tasks`"). Nothing is pushed.
3. **The `/implement-tasks` run, entirely on `openpdfstudio/8206`** (it never switches branches):
   - E2.1-E2.5 (D2): the worker writes `E2.<n> base: <sha>` under its section of the notes file, changes its files,
     commits them by name and pushes `openpdfstudio/8206` itself (E2.1's first push also takes the two preparation
     commits), starts the GitHub Actions run with `gh workflow run`, waits with `gh run watch --exit-status` (in the
     background, with `Monitor`), reads failures with `gh run view --log-failed`, fixes with another commit and push
     (never an amend of a pushed commit or a force push) and runs again, and records URLs, times and outputs in the
     notes file. The reviewer reviews `git diff <base>..HEAD` and the evidence. After the review the run commits the
     task record and the notes file and pushes (`git push origin HEAD`).
   - E2.4 runs the workflow only without a release; E2.5 makes the only release, `openpdfstudio/161.0.8206.1`, after
     E2.4's review, and normally commits nothing itself.
   - E2.6 is a normal task: the worker changes only notes and leaves them uncommitted; the run commits them and pushes,
     and its final notes commit is pushed too.

Resulting history on `openpdfstudio/8206` (oldest first, after `7766fa74d`): the epic rewrite, the plan commit, the
worker's commits of E2.1-E2.4 (one each, plus one per fix) each followed by the run's record commit, E2.5's record
commit (plus a release-job fix only if one was needed), E2.6's commit and the run's final notes commit. All touch only
`CLAUDE.md`, `openpdfstudio/` and `.github/`; the patch `8d22d401f` stays the only commit in PDFium's own files. The
tag `openpdfstudio/161.0.8206.1` points at the commit run B built. `openpdfstudio/8100` stays `5d1ee34f2` on `origin`.

## Before `/implement-tasks` (D1): steps for Claude in the planning session

Run in Git Bash at the repository root (`C:\Projects\pdfium`), after the plan is written and reviewed, and after
`/plan-tasks` has deleted its working dir `openpdfstudio/tasks/.planning-E2/` (its finish step): the folder must be gone
before step 1, so that neither the plan commit nor the run's `git add -A` can take in `analysis.md`, `decisions.md` or
the review files. Each check must give what its comment says; if one does not, or a command fails, stop, roll back
(below) and report to the owner. Nothing is pushed.

```bash
# 1. Check the starting state
git branch --show-current                                # openpdfstudio/8206
git fetch origin
git rev-parse HEAD origin/openpdfstudio/8206             # both 7766fa74d82d5cffb568ed0a48a0da790fc56330
test ! -e openpdfstudio/tasks/.planning-E2 && echo gone  # gone
git status --short             # exactly " M openpdfstudio/tasks/E2-build-and-package.md" and the seven plan files as ??
git ls-remote origin refs/heads/openpdfstudio/8100       # starts with 5d1ee34f2
gh api repos/Hendrik-W-Hansen/pdfium --jq .default_branch                 # openpdfstudio/8100
gh api repos/Hendrik-W-Hansen/pdfium/actions/permissions --jq .enabled    # true
gh workflow list -R Hendrik-W-Hansen/pdfium --all        # prints nothing (no workflows)
gh release list -R Hendrik-W-Hansen/pdfium               # prints nothing
git ls-remote origin 'refs/tags/*'                       # prints nothing
gh api repos/bblanchon/pdfium-binaries/commits/e70c28b09ea0bd74b72f8a2f846d325e5c2c9982 --jq .sha
                                                         # e70c28b09ea0bd74b72f8a2f846d325e5c2c9982 (E2.1's source)
gh release view chromium/8206 -R bblanchon/pdfium-binaries --json name --jq .name   # PDFium 161.0.8206.0

# 2. Default branch (D1): workflow_dispatch only offers workflows that are on the default branch
gh repo edit Hendrik-W-Hansen/pdfium --default-branch openpdfstudio/8206
gh api repos/Hendrik-W-Hansen/pdfium --jq .default_branch                 # openpdfstudio/8206
git ls-remote origin refs/heads/openpdfstudio/8100       # still starts with 5d1ee34f2

# 3. Commit the epic rewrite on its own, then the plan (fork files only, named explicitly)
git add openpdfstudio/tasks/E2-build-and-package.md
git commit   # "Rewrite the E2 epic for a build in this repository", ending with the session's attribution line
git add openpdfstudio/tasks/E2-overview.md openpdfstudio/tasks/E2.1-linux-build.md \
        openpdfstudio/tasks/E2.2-tc-tw-check.md openpdfstudio/tasks/E2.3-three-targets.md \
        openpdfstudio/tasks/E2.4-package.md openpdfstudio/tasks/E2.5-release.md \
        openpdfstudio/tasks/E2.6-record-build.md
git commit   # "Add the E2 task plan to the fork notes", ending with the session's attribution line

# 4. Check the result
git status --short                                       # empty
git log --oneline origin/openpdfstudio/8206..HEAD        # exactly the two commits of step 3
git diff --stat origin/openpdfstudio/8206 HEAD -- . ':(exclude)openpdfstudio/tasks'   # empty
```

Nothing is pushed here: E2.1's first push takes both commits along.

**Rollback** if the preparation stops halfway: `git reset origin/openpdfstudio/8206` if a commit was made (the epic
rewrite and the plan files stay in the working tree, unstaged and untracked as before; nothing was pushed). The default
branch may stay `openpdfstudio/8206` (harmless) or be set back with
`gh repo edit Hendrik-W-Hansen/pdfium --default-branch openpdfstudio/8100`. Then report to the owner.

## Starting the run

Before starting: the branch is `openpdfstudio/8206`, `openpdfstudio/tasks/.planning-E2/` is gone, `git status --short`
prints nothing and the GitHub default branch is `openpdfstudio/8206` (step 4 above).

Start `/implement-tasks` on `openpdfstudio/8206` with this scope. The orchestrator starts E2.1 right after the
preflight, so the notes-file rule, the check and the `[note]` lines must be in the scope:

```
/implement-tasks E2.1-E2.6 in openpdfstudio/tasks/ (E2-overview.md), starting on the branch openpdfstudio/8206
(prepared as E2-overview.md "Before /implement-tasks" describes), in support of
openpdfstudio/tasks/E2-build-and-package.md, openpdfstudio/README.md and
C:\Projects\open-pdf-studio\tasks\roadmap.md ("Patched PDFium", epic 035).
Context files: CLAUDE.md, openpdfstudio/tasks/E2-build-and-package.md, openpdfstudio/README.md,
openpdfstudio/building.md, C:\Projects\open-pdf-studio\tasks\roadmap.md (not owner-notes.md, owner-notes-E1.md or
E2-overview.md).
Notes file: openpdfstudio/tasks/owner-notes-E2.md. For this whole run it replaces the skill's default
<task dir>/owner-notes.md: create, read and write only this file (Progress table, [note] lines, Blocking and Summary
sections), and pass it as "Notes file:" to every task owner. Never open or write openpdfstudio/tasks/owner-notes.md or
openpdfstudio/tasks/owner-notes-E1.md; they are the records of earlier runs and stay untouched.
Commits and pushes: the workers of E2.1-E2.5 commit their own files by name on openpdfstudio/8206 and push it before
each GitHub Actions run, as their task files say (D2); the run commits each task's record and the notes file after the
review and pushes openpdfstudio/8206 to origin with git push origin HEAD after each task. Never push to upstream
(Google) or to bblanchon/pdfium-binaries, never push openpdfstudio/8100, never force-push and never amend a pushed
commit.
Right after the preflight creates the notes file, and before starting E2.1's owner: check that
openpdfstudio/tasks/owner-notes-E2.md exists and that git status --short -- openpdfstudio/tasks/owner-notes.md
openpdfstudio/tasks/owner-notes-E1.md prints nothing; if either fails, stop and tell the owner. Then add these lines
word for word to the notes file, each under its task's section (create "## Task E2.1" to "## Task E2.6" if needed).
Under each of "## Task E2.1", "## Task E2.2", "## Task E2.3", "## Task E2.4" and "## Task E2.5", with <ID> replaced by that task's ID:
- [note] Where to start: this task's work is committed and pushed by the worker (D2). For this task, "uncommitted changes" means only uncommitted changes to files outside openpdfstudio/tasks/, or commits after the commit named in the line "<ID> base:" of this section. The notes file and other files under openpdfstudio/tasks/ are not this task's work; with neither of those and no review files, go to step 1.
- [note] Before step 6 (commit): after git fetch origin, do not commit, and report STATUS: blocked, if git status --short lists anything outside openpdfstudio/tasks/, or git status --short -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md prints anything, or git rev-parse HEAD differs from git rev-parse origin/openpdfstudio/8206, or git log --format=%h <base>..HEAD -- . ':(exclude)openpdfstudio' ':(exclude).github' ':(exclude)CLAUDE.md' prints anything, with <base> from the line "<ID> base:" of this section.
- [note] Review: this task's change is committed and pushed by the worker (D2). Review git diff <base>..HEAD and git log <base>..HEAD, with <base> from the line "<ID> base:" in this section, against the task file, together with the run evidence in this section. The uncommitted changes are only the run's notes and task files. The build and tests of this task are its recorded GitHub Actions runs: verify them yourself with gh run view <id> -R Hendrik-W-Hansen/pdfium --json conclusion,headSha,jobs and the log greps of the task file (for E2.5 also gh release view openpdfstudio/161.0.8206.1 -R Hendrik-W-Hansen/pdfium and git ls-remote origin 'refs/tags/*'), and check that the headSha of each last green run is the reviewed HEAD, or, where the task file lets a fix go without a new run, that git diff --name-only <headSha> HEAD lists only the files it allows. Never start a workflow run, rerun one, or create, edit or delete a release or tag.
Under "## Task E2.6":
- [note] Where to start: for this task, "uncommitted changes" means only changes to CLAUDE.md, openpdfstudio/README.md, openpdfstudio/updating.md or openpdfstudio/building.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with none of those four changed and no review files, go to step 1.
- [note] Before step 6 (commit): do not commit, and report STATUS: blocked, if git status --short lists any file outside openpdfstudio/ other than CLAUDE.md, or git status --short -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md openpdfstudio/patches.md openpdfstudio/build openpdfstudio/check openpdfstudio/package prints anything.
```

Why the lines: whenever a task's owner runs "Where to start", `git status --short` shows at least the notes file, which
it would otherwise read as the task's own work; and the work of E2.1-E2.5 is committed and pushed before the review,
which the default rule does not look at. The "Before step 6" lines are the safety net: the run stops before its commit
and push if a file outside the notes changed, if an earlier run's record was touched, if the worker's work is not
pushed, or if a worker commit touched PDFium's own files. The "Review" line tells the reviewer where the change is,
and that the task's build and tests are the recorded runs, which it checks with `gh` but never starts, reruns or
releases itself (its standing rule is to run the build and tests itself).

Whoever starts the run (the owner, or Claude) checks once after the preflight, before E2.1's first push:
`openpdfstudio/tasks/owner-notes-E2.md` exists and has the Progress rows and the `[note]` lines, and
`git status --short -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md` prints nothing. If the
run was started without the lines, or wrote into one of the old notes files, stop it, restore that file with
`git checkout HEAD -- <file>`, add the lines to `owner-notes-E2.md` and start it again.

## After the run

Run in Git Bash at the repository root, on `openpdfstudio/8206`, once the run's Summary is committed:

```bash
git fetch origin
git status -sb                                           # first line has no [ahead ...]; nothing else listed
git ls-remote origin refs/heads/openpdfstudio/8206       # the hash of git rev-parse HEAD
git ls-remote origin refs/heads/openpdfstudio/8100       # starts with 5d1ee34f2
git log --format='%h %s' upstream/chromium/8206..HEAD -- . ':(exclude)openpdfstudio' ':(exclude).github' ':(exclude)CLAUDE.md'
                                                         # exactly one line: 8d22d401f, the patch
git diff --stat 7766fa74d HEAD -- openpdfstudio/tasks/owner-notes.md openpdfstudio/tasks/owner-notes-E1.md   # empty
gh api repos/Hendrik-W-Hansen/pdfium --jq .default_branch                 # openpdfstudio/8206
gh release list -R Hendrik-W-Hansen/pdfium               # exactly openpdfstudio/161.0.8206.1
git ls-remote origin 'refs/tags/*'                       # exactly one line, refs/tags/openpdfstudio/161.0.8206.1
```

If the branch is ahead of `origin` (a push failed during the run, which the run only notes), push it with
`git push origin HEAD` and run the checks again.

## Decisions

From the epic (owner, 2026-12-11 to 2026-12-14):

- Epic D1: All three platforms now: `win-x64`, `linux-x64` and `mac-arm64` (NuGet RID `osx-arm64`), so every platform
  the app builds gets the patched binary and the stock packages can go. No `win-x86`, `arm64` Windows, musl, Android,
  iOS or WASM. `enable_v8` stays false (no V8, no XFA, as today).
- Epic D2: Built from `openpdfstudio/8206` (E1), version `161.0.8206.1`. The last number counts our builds of that
  branch: `.2` is a rebuild after a fix to `openpdfstudio/8206`, and a new branch starts again at `.1`.
- Epic D3: The package goes to a local feed in the app repository: a folder named in the app's `nuget.config`, the
  `.nupkg` committed. No account, token or secret, locally or in the app's CI. This epic stops at a verified package
  released on GitHub. Adding it to the app's feed and changing the app is app epic 035.
- Epic D4: One package, `OpenPdfStudio.PDFium`, with `runtimes/win-x64/native/pdfium.dll`,
  `runtimes/linux-x64/native/libpdfium.so` and `runtimes/osx-arm64/native/libpdfium.dylib`, README and licences: one
  file per version in the app's feed and one reference in the csproj.
- Epic D5: The build lives in this repository, not in a fork of pdfium-binaries. We copy the pdfium-binaries files we
  need, for our three targets only, as fork files, and record the pdfium-binaries commit they came from. Changes in
  pdfium-binaries are taken by hand when we move to a new PDFium branch (compare their `steps/` and `patches/` since
  the recorded commit). The build patches stay patch files applied at build time; they never become commits in
  PDFium's code, so the one-commit-per-patch rule still holds.
- Epic, archives (2026-12-12): every release keeps its `.tgz` archives and its `.nupkg`, for good.
- Epic, check PDF (2026-12-12): the `Tc`/`Tw` check builds a small one-page PDF in memory (Helvetica,
  `3 Tc (HelloWorld) Tj` and `5 Tw (Hello World) Tj`). No file to keep and no download.
- Epic, runs (2026-12-12): the `/implement-tasks` run starts and watches the workflow runs itself with `gh`
  (`gh workflow run`, `gh run watch --exit-status`, `gh run view --log-failed`) and records run URLs and times.

From the planning (owner, 2026-12-14, `/plan-tasks`):

- D1: Run start: how are runs on `openpdfstudio/8206` started, given that `gh workflow run` needs the workflow on the
  default branch (`openpdfstudio/8100` today, never pushed again)? → Default branch `openpdfstudio/8206`, set by
  Claude: in the preparation before the run, Claude runs
  `gh repo edit Hendrik-W-Hansen/pdfium --default-branch openpdfstudio/8206` and checks it. `openpdfstudio/8100` stays
  unchanged on `origin`. At each later move the default branch moves to the new branch (E2.6 writes this into
  `updating.md`). Nothing for the owner to do by hand.
- D2: Commits: who commits and pushes the workflow and build files of E2.1-E2.5? → The worker commits and pushes: the
  worker commits its own files by name on `openpdfstudio/8206` and pushes before each run (fast-forward only; a fix is
  another commit; never an amend of a pushed commit or a force push). The reviewer reviews `git diff <base>..HEAD` and
  the recorded run evidence; after the review the run commits the task record and the notes file and pushes. All are
  fork files; the patch stays the only commit in PDFium's own files. E2.6 is a normal task with one commit by the run.
  All work stays on `openpdfstudio/8206`.
- D3: DLL text: should our `pdfium.dll`'s file description name our build? → Yes: E2.1 changes the line in the copied
  `patches/win/resources.rc` to "PDFium (compiled by github.com/Hendrik-W-Hansen/pdfium)"; `CompanyName` "Google Inc."
  and the PDFium copyright stay.

## Assumptions

- **A1. Source commit `e70c28b09` of pdfium-binaries `master`** (2026-12-13), pinned in E2.1 and recorded in
  `openpdfstudio/build/README.md`. It is three commits after `eef255536`, from which bblanchon built the stock
  `chromium/8206` release (NuGet 161.0.8206.0); the differences add `revinfo.json` to the staging folder and the
  licence files `brotli.txt` and `libyuv.txt`, and touch neither the exports nor `Tc`/`Tw`. Newer commits on his
  `master` are not taken in by this run.
- **A2. Layout.** bblanchon's copies under `openpdfstudio/build/` with his relative paths, byte for byte, so a later
  `diff -r` against his tree shows only his changes: `.gitattributes`, `.gitignore` (both root-anchored, so they work
  nested), `LICENSE`, `steps/00`-`09`, `patches/PDFiumConfig.cmake`, `shared_library.patch`, `public_headers.patch`,
  `clang_rt.patch`, `mac/build.patch`, `win/build.patch`, `win/resources.rc` and `example/` (22 files), plus our
  `README.md` there. `build.sh` and `steps/10-pack.sh` are left out (local builds; CLAUDE.md forbids local builds), as
  are the patches for other targets, V8 and static builds, his nuspecs, `.targets` files and icons. Our own files are
  in `openpdfstudio/check/`, `openpdfstudio/package/` and `.github/workflows/`. On the Windows runner the source path
  (`D:\a\pdfium\pdfium\openpdfstudio\build\pdfium`) is two characters longer than bblanchon's
  (`D:\a\pdfium-binaries\pdfium-binaries\pdfium`); a path-length failure would show in E2.3 and is reported, not
  worked around.
- **A3. Exactly two changed lines in the copies**: `02-checkout.sh` line 3 reads `PDFium_REPO_URL` with Google's URL as
  the default (so bblanchon's URL stays visible and a later diff is one line), and the `FileDescription` line of
  `patches/win/resources.rc` (D3). Everything else that differs from his build (branch and commit, working directory,
  sparse checkout, commit check, three targets, trimmed inputs) lives in our workflow files.
- **A4. Workflow names**: `build.yml` (reusable) and `build-one.yml` keep bblanchon's names (adapted copies, with a
  header comment naming the source commit and the MIT licence); `check.yml` and `build-all.yml` are ours (the latter
  modelled on his "Build all": all targets, pack, release).
- **A5. The build checks out the branch the workflow runs on and verifies `$GITHUB_SHA`**, rather than passing a
  commit to `gclient sync -r`: it keeps `02-checkout.sh` at one changed line, and `gclient`'s handling of a bare commit
  with `--no-history` is untried. A push to the branch during a run makes the builds fail with a clear message; no
  worker pushes while one of its runs is going. The default branch being `openpdfstudio/8206` (D1) also helps a shallow
  clone find the branch.
- **A6. Negative control from bblanchon's stock archives** (`gh release download chromium/<build> -R
  bblanchon/pdfium-binaries`) in every check run, not an extra stock build: stronger than "shown once" and costs no
  build. The same archives are the stock side of the export comparison (the same build as NuGet 161.0.8206.0).
- **A7. Pass or fail by text width** (before the change, and after save and reload, within 0.01), with the changed
  fill colour as proof that the content was regenerated; saved streams are compressed, so searching the bytes for `Tc`
  would need inflating. The check runs in jobs of its own on `windows-2022`, `ubuntu-24.04` and `macos-15`, not in
  bblanchon's `09-test.sh` (which runs nothing on mac arm64 and is his file).
- **A8. One version, `161.0.8206.1`, for all runs of this epic**; trial runs are not releases. `resolve` refuses a
  release whose tag exists, so `.1` is released once. `resolve` also requires bblanchon's release `chromium/<build>`
  named `PDFium <major>.0.<build>.0`, so the version's major number matches the stock build the checks compare with.
- **A9. Package details**: licence expression `BSD-3-Clause AND Apache-2.0` (PDFium's `LICENSE`), not bblanchon's
  `Apache-2.0`; every file of the three builds' `licenses/` (union; includes `libjpeg_turbo.md`/`.ijg`); bblanchon's
  MIT `LICENSE` stays in the archives only (it covers his build scripts, not the binary), and the app keeps its
  `licenses/pdfium-binaries.txt` (E2.6 says so in the hand-over, since the binary is still built with his scripts and
  patches); `repository` and
  `projectUrl` this repository, with branch and commit; authors "Open PDF Studio"; no icon; placeholders
  `lib/native/_._` and `lib/netstandard2.0/_._` with groups `native` and `netstandard2.0`, as bblanchon's packages
  have, kept because the test restore shows them harmless (epic: keep unless a restore shows they are not needed); no
  `build/` or `buildTransitive/` targets, headers or `.lib` in the package (the archives have them). Packing on
  `windows-latest` with `nuget pack`, as bblanchon does, and it fails on any warning; a warning about file placement is
  reported to the owner, not worked around.
- **A10. Release details**: tag `openpdfstudio/<version>` on the built commit (`refs/tags/`, no clash with the branch
  `refs/heads/openpdfstudio/8206`), title `PDFium <version> (Open PDF Studio)`, assets the three archives, the `.nupkg`
  and `SHA256SUMS`, no provenance attestation. The notes name the repository, branch, commit built, Google's base
  (merge-base with a shallow fetch of `chromium/<build>`) and the patch commits (`git log <base>..<commit>` outside
  `openpdfstudio/`, `.github/` and `CLAUDE.md`; exactly `8d22d401f` today), and the run. A draft left by a failed job
  may be deleted; a published release is never deleted or edited. "Immutable releases" stays off (the owner may turn it
  on under Settings, General, Releases; nothing in the plan depends on it).
- **A11. The release is a task of its own after E2.4's review**, run from `HEAD`, whose files equal run A's commit
  apart from `openpdfstudio/tasks/` (the run's record commits in between change only notes). The released binaries are
  rebuilt by run B and pass the same checks and pack checks before the `release` job runs.
- **A12. Notes file `openpdfstudio/tasks/owner-notes-E2.md`** (E1's D4 foresaw it); `owner-notes.md` and
  `owner-notes-E1.md` are never opened or written, and every "Before step 6" line blocks if either changed.
- **A13. `.github/` becomes a fork file in E2.1**, in the change that adds it: `CLAUDE.md` (the opening paragraph and
  the rule "Fork files are separate commits") and `README.md` ("The commits on an `openpdfstudio/*` branch"). E2.6 does
  the rest of the notes, including a release rule in `CLAUDE.md`.
- **A14. Test restores** run in the worker's scratchpad with their own `globalPackagesFolder`, so the user's NuGet
  cache never holds a test copy of `OpenPdfStudio.PDFium` 161.0.8206.1 that could shadow the real one in app epic 035.
  nuget.org stays a second source for anything the SDK needs.
- **A15. Limits**: about three runs per run kind before a task reports blocked (four for E2.2's short runs); never a
  workaround in the copied scripts or in the checks for a failure the task tests (checkout from GitHub fails, our
  binary fails the check, export lists differ, a full disk, a Windows path that is too long): those go to the owner.
- **A16. Fixes after a release** on a branch without Google's cherry-picks (such as `chromium/8206`) are new commits
  on `openpdfstudio/<build>`, pushed normally, never an amend, rebase or force push; the next build is `161.0.8206.2`.
  `updating.md`'s rebase with `--force-with-lease` stays for branches that get cherry-picks; it rewrites the commits of
  earlier releases, which their tags keep. Every release's archives and package are kept for good, and
  `build-all.yml` builds only a branch tip, so an older binary is fetched from its release, not rebuilt. E2.6 writes
  this into `building.md`, `updating.md` and `README.md` ("Branches").
- **A17. E2.6 changes only fork notes** (`building.md`, `README.md`, `updating.md`, `CLAUDE.md`); the epic files,
  `patches.md` and the app (including its `tasks/roadmap.md`, which still describes a fork of pdfium-binaries; app
  epic 035 reads `building.md`) are not changed. `updating.md` gets: a move carries `.github/` and
  `openpdfstudio/build/` along; the default branch moves to the new branch with
  `gh repo edit Hendrik-W-Hansen/pdfium --default-branch openpdfstudio/<build>` once that branch is pushed (D1);
  compare pdfium-binaries since the recorded commit; then build `<major>.0.<build>.1`.
- **A18. Pushing `.github/workflows/`** works with the existing Git Credential Manager login (its GitHub sign-in
  normally includes the `workflow` scope). If E2.1's first push is refused for a missing workflow permission, E2.1
  stops as blocked before any run, and the owner's one hand step is `gh auth setup-git` ("Who does what", 1). Nothing
  else is tried; the worker does not change the credential setup.
- **A19. The epic rewrite is committed by the preparation**, in a commit of its own before the plan commit, so the run
  starts from a clean tree and the epic the tasks name is in the history.
- **A20. No CI run of PDFium's unit tests** in these workflows (the epic does not ask for it); the Docker `test.sh`
  stays the way to run them. bblanchon's `example` still runs in every Linux and Windows build (`09-test.sh`).
- **A21. Run evidence lives in the notes file.** The reviewer cannot read a worker's scratchpad, so each worker copies
  the key lines of its runs (URLs, job times, check lines, listings) under its section; the record lines named in the
  tasks (`E2.1 green run:`, `E2.4 run A (no release):`, ...) are read by later tasks and keep their form.
- **A22. Recorder messages** for the run's commits: "Record task E2.1, the linux-x64 build from this repository, in
  the fork notes", "Record task E2.2, the Tc/Tw check, in the fork notes", "Record task E2.3, the three-target build,
  in the fork notes", "Record task E2.4, the package of 161.0.8206.1, in the fork notes", "Record task E2.5, the
  release 161.0.8206.1, in the fork notes" and "Record the build, the release 161.0.8206.1 and the hand-over to app
  epic 035 in the fork notes (task E2.6)". Worker commits have plain English summaries ending in `(task E2.<n>)`, the
  local git user as author and the session's attribution line.
- **A23. The run's context files leave out `E2-overview.md`** (precedent E1): each worker works from its task file,
  which restates the decisions it needs.
