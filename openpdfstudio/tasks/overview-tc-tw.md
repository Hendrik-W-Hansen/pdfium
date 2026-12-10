# The Tc/Tw patch (patches.md section 1) — task overview

Source: `openpdfstudio/patches.md`, section 1 ("Write `Tc` and `Tw` for rewritten text objects") only; section 2
(optional patches) is out of scope. Owner's scope: the Tc/Tw patch, following `CLAUDE.md`, in support of the vision in
`openpdfstudio/README.md` and the app's `tasks/roadmap.md` ("Patched PDFium", epic 035).
Context files: `C:\Projects\pdfium\CLAUDE.md`, `openpdfstudio/README.md`, `openpdfstudio/updating.md`,
`openpdfstudio/building.md`, `C:\Projects\open-pdf-studio\tasks\roadmap.md` (section "Patched PDFium" and the 035 row)

## Tasks

| ID | Title | Depends on | Goal in one line |
|---|---|---|---|
| 1 | [Local Docker build and test run](1-docker-test-build.md) | — | `openpdfstudio/test.sh` builds and runs `pdfium_unittests` and `pdfium_embeddertests` from the working tree in Docker, `building.md` records times and the baseline of failing tests, `README.md` allows several fork-file commits (fork-file commit) |
| 2 | [Write Tc and Tw for text objects, reset text state per stream](2-write-tc-tw.md) | 1 | The patch: `ProcessText` writes `Tc`/`Tw` when non-zero, `ProcessDefaultGraphics` writes `0 Tc 0 Tw 100 Tz 0 Ts`, four unit tests, one PDFium-style commit touching only PDFium's files, made by the worker (staged by name, D5) |
| 3 | [Record the patch in the fork notes](3-record-patch-in-notes.md) | 2 | `patches.md` section 1 records the commit, the reset, the tests and the final message, and corrects "Not needed" for `Tz`/`Ts` (fork-file commit) |

The tasks are run by `/implement-tasks`, which commits each task with `git add -A` and the recorder's message after the
review, then pushes `openpdfstudio/8100` to `origin` (D4). Tasks 1 and 3 leave their change uncommitted and unstaged
for that, as the worker's rules ask. Task 2 cannot: a `git add -A` commit would mix fork files into the patch. So its
worker makes the patch commit itself, staging the two PDFium files by name, and amends it in fix rounds, which D5
allows for this run against the worker rule "Do not commit, stage, stash, switch branches or rewrite git history";
task 2's file quotes D5 where it applies. The reviewer reviews that commit plus the uncommitted working tree; the run's
own commit after recording then holds only fork files.

**Before starting `/implement-tasks`:**

1. Commit the plan as its own fork-file commit (D3), so the run starts on a clean working tree: `git add
   openpdfstudio/tasks/` and `git commit` with the message "Add the Tc/Tw task plan to the fork notes" (everything
   under `openpdfstudio/tasks/`: the task files and this overview). Do not push it by hand; the run's first push takes it
   to `origin` (D4). Otherwise the preflight finds `?? openpdfstudio/tasks/`, which no resumed run explains, and asks.
   If it asks anyway, answer "these are the task files of this run; leave them uncommitted, task 1's commit takes them
   in".
2. Start the run with a scope that tells the orchestrator to add four lines to the notes file right after the
   preflight creates it, before task 1's owner starts. Whenever a task's owner runs "Where to start" (flow.md), `git
   status --short` shows at least the notes file `openpdfstudio/tasks/owner-notes.md`: before task 1 because the
   preflight has just created it and the orchestrator has marked task 1 `in progress`; before tasks 2 and 3 because the orchestrator has
   marked the previous task `done` and the next one `in progress`, and those Progress table changes are committed only
   with the next task's commit. "Where to start" would read that as the task's own uncommitted work and go to step 2
   (review) instead of step 1 (implement). So each task's section gets a `[note] Where to start` line that says which
   changes count as that task's work. The other rules of "Where to start" stay as they are: a task whose own changes,
   patch commit or review files are already there (a resumed run) still continues at step 2 or later, and a recorded
   task at step 6. The fourth line is a safety net for task 2 that does not depend on its worker: if the patch commit
   was not made, the run stops before anything is pushed. Scope to use:

   ```
   /implement-tasks 1-3 in openpdfstudio/tasks/ (overview-tc-tw.md), in support of openpdfstudio/patches.md
   section 1, openpdfstudio/README.md and C:\Projects\open-pdf-studio\tasks\roadmap.md ("Patched PDFium", epic 035).
   Right after the preflight creates openpdfstudio/tasks/owner-notes.md, and before starting task 1's owner, add
   these lines word for word to the notes file, each under its task's section (create "## Task 1", "## Task 2" and
   "## Task 3" if they are not there).
   Under "## Task 1":
   `- [note] Where to start: for this task, "uncommitted changes" means only changes to openpdfstudio/test.sh, openpdfstudio/building.md or openpdfstudio/README.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with none of those three changed and no review files, go to step 1.`
   Under "## Task 2":
   `- [note] Where to start: for this task, "uncommitted changes" means only a HEAD commit whose subject (git log -1 --format=%s) is "Write Tc and Tw when generating text object content", or a change to a file outside openpdfstudio/. The notes file and other files under openpdfstudio/ are not this task's work, so with neither of those and no review files, go to step 1.`
   `- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/, do not commit; report STATUS: blocked.`
   Under "## Task 3":
   `- [note] Where to start: for this task, "uncommitted changes" means only a change to openpdfstudio/patches.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with patches.md unchanged and no review files, go to step 1.`
   ```

   The orchestrator starts task 1 without waiting after the preflight, so there is no moment to add the lines by
   hand. If the run was started without them, stop it, add the four lines to the notes file it created, and start it
   again (the notes file then explains the uncommitted state as a resumed run).

Resulting history on `openpdfstudio/8100` (oldest first): the fork-notes commit `ace16a13c`; the plan commit ("Add
the Tc/Tw task plan to the fork notes": `openpdfstudio/tasks/`); task 1's fork-file commit ("Add a local Docker test
build for the fork (task 1)": `test.sh`, `building.md`, `README.md`, the recorded task file and the notes file); the
patch commit ("Write Tc and Tw when generating text object content", the only commit with that subject, made by task
2's worker under D5); task 2's fork-file commit ("Record task 2 of the Tc/Tw plan in the fork notes": the recorded
task file and the notes file, which names the patch commit in a `[note] Patch commit: ...` line, because the Progress
table shows this fork-file commit's hash for task 2); task 3's fork-file commit ("Record the Tc/Tw patch in the fork
notes (task 3)"); and a final commit of the notes file by the run. The recorder writes the fork-file subjects, so their
wording may differ slightly from these; task 3 checks the history by content. Each is pushed to `origin` after its
task; nothing is pushed to `upstream`.

## Decisions

- D1: How should the patch be compiled and its unit tests run? → Local, in Docker: a script `openpdfstudio/test.sh`
  builds `pdfium_unittests` and `pdfium_embeddertests` for Linux in a Docker container; the checkout and build live in
  a Docker volume, not in `C:\Projects\pdfium`. This is the owner's explicit permission to build locally in that way.
- D2: Should regenerated content also reset Tc and Tw to 0 at the start of each stream it writes? → Reset at stream
  start, and reset Tz and Ts there as well: add "0 Tc 0 Tw 100 Tz 0 Ts" to ProcessDefaultGraphics, with a test that
  each of the four is reset (untouched content leaving 3 Tc, 5 Tw, 150 Tz and 4 Ts, followed by a rewritten or new
  stream with text). Text objects still get `Tc`/`Tw` written in ProcessText when non-zero, as patches.md describes.
- D3: May the tasks add further fork-file commits, each separate from the patch? → Yes, separate commits in any order:
  every fork-file commit stays apart from the patch commit, so the patch can still be cherry-picked or uploaded alone.
  A task (task 1) updates README.md ("The commits on an openpdfstudio/* branch") to say fork-file commits (never
  offered upstream) plus one commit per patch.
- D4: May the `/implement-tasks` run push `openpdfstudio/8100` (task commits, the patch commit and the notes) to
  `origin` after each task? → Yes. Pushing `openpdfstudio/8100` to `origin` is allowed for this run; the patch is then
  on the fork for epic 035's CI build. `upstream` is never pushed. (Answer to review-1 F2.)
- D5: May task 2's worker make and amend the patch commit itself, against the task-worker rule "Do not commit, stage,
  stash, switch branches or rewrite git history"? → Yes, for this run only: in implement and fix mode, task 2's worker
  may stage the two PDFium files by name, make the patch commit, amend it while `git branch -r --contains HEAD` is
  empty, and use `git checkout HEAD~1 -- <file>` / `git checkout HEAD -- <file>` for the revert check. The task file
  says that it overrides the general rule for these steps. (Answer to review-3 F12.)

## Assumptions

- **One patch commit, summary line unchanged.** The stream-start reset of D2 is part of the same patch commit (same
  problem: the generator must reproduce the stored text state). The summary line from patches.md stays; the body gets
  a second paragraph on the reset. No `Bug:` line, no Gerrit upload; the commit reaches `origin` only through the
  run's push (D4).
- **Where the reset goes.** Appended to the first line of `ProcessDefaultGraphics`, before the default `gs`, in the
  order of D2 (`0 Tc 0 Tw 100 Tz 0 Ts`). Not in `ProcessPageObjects`: form XObjects and annotation appearance streams
  start from their own default state.
- **Resetting `Tz` and `Ts` is also needed, not only harmless.** The parser folds `Tz` into the text matrix and `Ts`
  into the position, so the `Tm` that `ProcessText` writes already contains them; inherited values would be applied a
  second time. Task 3 corrects patches.md's "Not needed" accordingly.
- **D2's test uses a new stream** (the "add text" case), which D2 allows; the exact-string test of
  `ProcessDefaultGraphics` covers rewritten streams, which go through the same function. Each of the four operators
  has its own assertion (char space, word space, `a` of the text matrix, `f` of the text matrix).
- **Tests.** Four new unit tests (`ProcessTextWithCharAndWordSpace`, `ProcessDefaultGraphicsResetsTextState`,
  `TextStateRoundTrip`, `NewStreamDoesNotInheritTextState`); the existing `ProcessText` and `ProcessStandardText`
  stay unchanged as the "no spacing, same output" check. `TextStateRoundTrip` also has a second object without spacing
  in the same stream, which covers the roadmap's "two objects in one stream, one with `Tc` and one without". Task 2
  also checks that the four tests fail without the code change. No embedder test (patches.md asks for one only if
  upstream asks).
- **Embedder expectations are not changed by the run.** If the full run shows a new failure compared with task 1's
  baseline: a mistake in the change is fixed; an expectation that is out of date because the new rendering is correct
  is not updated (such expectations may differ per platform and renderer, and the local build only checks Linux). The
  worker records it in the notes file and the task is blocked for the owner. The analysis expects no such failure.
- **Not fixed:** text state that a regenerated stream used to leave for later, untouched streams (the regenerated
  stream is wrapped in `q ... Q`, as for colours and line width today).
- **Docker build details** (task 1): image `pdfium-build-env` from `ubuntu:24.04` built by the script, volume
  `pdfium-build`, Release build with DCHECKs (`is_debug=false dcheck_always_on=true`), no V8/XFA, Linux sysroot
  installed with `install-sysroot.py` (PDFium's `DEPS` has no sysroot hook). The script builds the working tree
  including uncommitted and untracked changes, via a patch made with a temporary git index (the real index and working
  tree are not touched) and applied as a throwaway commit inside the container.
- **Formatting.** `test.sh --format` runs `git-clang-format --force` (fetched by `DEPS`) with the checkout's
  clang-format on the lines changed against `HEAD`, so Google's code is not reformatted; `--force` because the files
  to format always have unstaged changes, which git-clang-format otherwise refuses to touch. Whole-file formatting is
  only a fallback.
- **The plan is committed before the run** ("Add the Tc/Tw task plan to the fork notes", see above) rather than taken
  into task 1's commit: it keeps the preflight from asking about untracked files. The run's own notes file
  (`owner-notes.md`, created by the preflight) is always uncommitted when a task starts (before tasks 2 and 3 because
  of the Progress table changes); the scope's `[note] Where to start` line in each task's section tells its owner
  which changes are that task's work and which are not.
- **`testing/corpus` is not fetched** (`checkout_testing_corpus: False` in the volume's `.gclient`): neither test
  binary needs it.
- **Long runs.** `test.sh` always ends with `test.sh: done, exit <code>`; the workers run long builds in the background
  and wait for that line with the `Monitor` tool, never ending their turn while a run is going.
- **Baseline.** Embedder tests may fail on a local Linux build for reasons unrelated to the patch; task 1 records them
  on the unpatched branch and task 2 must add none.
- **`CLAUDE.md` is not changed.** Its rule "Do not build locally unless asked" stays; D1 is the ask for this work, and
  `building.md` documents the Docker build. Whether to name `test.sh` in `CLAUDE.md` is left to the owner.
- **No executable bit for `test.sh`.** It is always run as `bash openpdfstudio/test.sh`, so task 1 does not stage it
  with `--chmod=+x`; task 1 needs no exception to the worker's rules.
- **Task IDs in the fork-file subjects.** The recorder's rules ask for a message that names the task, so the messages
  given to it are "Add a local Docker test build for the fork (task 1)", "Record task 2 of the Tc/Tw plan in the fork
  notes" and "Record the Tc/Tw patch in the fork notes (task 3)".
- **Task files and commits.** The patch commit contains only PDFium's files (staged by name by task 2's worker, D5); task
  files and the overview go in the plan commit before the run; the recorded task files, the notes file and
  other fork files go in the run's fork-file commits, each with its own subject.
- **Checking that the tests catch the bug** is done after the patch commit, by taking the unpatched generator from
  `HEAD~1` and restoring it from `HEAD`, so it works the same in the first pass and in fix rounds.
- **Out of scope:** the app side and the app's `roadmap.md` (epic 035), a Windows build, the optional patches, staying
  on `chromium/8100` (no move to a newer release).
