# E1: move the Tc/Tw patch to `chromium/8206` — task overview

Source: `openpdfstudio/tasks/E1-move-patch-to-8206.md` (epic E1). Planned on 2026-12-11.
Context files: `C:\Projects\pdfium\CLAUDE.md`, `openpdfstudio/README.md`, `openpdfstudio/patches.md`,
`openpdfstudio/updating.md`, `openpdfstudio/building.md`, `openpdfstudio/test.sh`,
`C:\Projects\open-pdf-studio\tasks\roadmap.md` ("Patched PDFium", epic 035; the vision),
`C:\Projects\open-pdf-studio\tasks\036-own-pdfium-bindings.md` ("PDFium 8206 (036.12)"),
`openpdfstudio/tasks/overview-tc-tw.md` (precedent: decisions D3 to D5 of the Tc/Tw run).

The epic's own decisions are called **epic D1-D3** here; the planning decisions are **D1-D4**.

## Tasks

| ID | Title | Depends on | Goal in one line |
|---|---|---|---|
| E1.1 | [Docker test build and baseline on chromium/8206](E1.1-docker-baseline-8206.md) | — | `test.sh` builds from a clean `out/Release` after a `DEPS` change, and `building.md` has the unit and embedder baseline of plain `chromium/8206` (fork-file commit by the run) |
| E1.2 | [Carry the Tc/Tw patch to chromium/8206 as one PDFium commit](E1.2-move-patch-commit.md) | E1.1 | The patch on `openpdfstudio/8206` as one PDFium-style commit made by the worker (D2): same code and four tests as `f476d5c3a`, Google's four `GenerateContent*` expectations and the two save sizes updated for the reset; the tests fail without it; suites as in the baseline |
| E1.3 | [Fork notes for chromium/8206 and the app after epic 036](E1.3-notes-after-036.md) | E1.2 | `CLAUDE.md`, `README.md`, `patches.md`, `updating.md` and `building.md` describe the fork on 8206 and the app's own bindings (fork-file commit by the run) |

The epic's step 6 (push) needs no task: the run pushes after each task (D3).

## Who does what

1. **The planning session (Claude, after the review of this plan), D1:** fetches `chromium/8206`, creates
   `openpdfstudio/8206` from it without tracking, cherry-picks the 8 fork-file commits of `openpdfstudio/8100` and
   commits this plan. Exact steps below ("Before `/implement-tasks`"). Nothing is pushed.
2. **The `/implement-tasks` run, entirely on `openpdfstudio/8206`** (it never switches branches):
   - E1.1: the worker changes `test.sh` and `building.md`; the run commits them with `git add -A` and makes the first
     push, `git push -u origin HEAD`, which creates `origin/openpdfstudio/8206` (plan and baseline, no patch yet).
   - E1.2: the worker runs `git cherry-pick --no-commit f476d5c3a`, rebuilds the conflicting unit test file, updates
     the six `GenerateContent*` strings, measures the sizes, and makes the patch commit itself, staging the three
     PDFium files by name (D2); then the revert check and the whole suites. The run then commits only fork files (the
     recorded task file and the notes file) and pushes.
   - E1.3: the worker updates the five notes files; the run commits them and pushes, and its final notes commit is
     pushed too.

Resulting history on `openpdfstudio/8206` (oldest first): the 8 fork-file commits from 8100 (new hashes), the plan
commit, E1.1's commit, the patch commit, E1.2's record commit, E1.3's commit and the run's final notes commit.
`git log --oneline upstream/chromium/8206..openpdfstudio/8206` lists only these, and the patch is the only one that
touches PDFium's files. `openpdfstudio/8100` is not changed and not pushed; on `origin` it stays `5d1ee34f2`. (Local
`openpdfstudio/8100` is one commit ahead, `f31035304`, the epic briefs; it is carried over to 8206 by the preparation
and is the owner's to push or leave.)

## Before `/implement-tasks` (D1): steps for Claude in the planning session

Run on `openpdfstudio/8100`, in Git Bash at the repository root (`C:\Projects\pdfium`), after the plan is written and
reviewed, and after `/plan-tasks` has deleted its working dir `openpdfstudio/tasks/.planning-E1/` (its finish step):
the folder must be gone before step 1, so that neither the plan commit nor the run's `git add -A` can take in
`analysis.md`, `decisions.md` or the review files. Each check must give what its comment says; if one does not, or a
command fails, stop, roll back (below) and report to the owner. Nothing is pushed.

```bash
# 1. Fetch (epic step 1)
git fetch upstream refs/heads/chromium/8206:refs/remotes/upstream/chromium/8206
git fetch origin
git log --oneline 9469fd74d..upstream/chromium/8206    # empty on 2026-12-11; any lines come along (E1.3 names them)
git diff --stat 9469fd74d upstream/chromium/8206 -- core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp \
    core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp fpdfsdk/fpdf_save_embeddertest.cpp
                                                        # must be empty: E1.2's line numbers are for 9469fd74d
git rev-parse --short origin/openpdfstudio/8100         # must be 5d1ee34f2 (local 8100 is f31035304, one ahead)

# 2. Check the starting state
git branch --show-current                               # openpdfstudio/8100
git status --short                                      # exactly the four plan files, untracked (??)
test ! -e openpdfstudio/tasks/.planning-E1 && echo gone  # gone (/plan-tasks deleted its working dir)
git rev-list --reverse upstream/chromium/8100..openpdfstudio/8100 -- CLAUDE.md openpdfstudio
                                                        # exactly the 8 commits listed below, in that order

# 3. Make the branch, without upstream tracking (else it would track Google's branch)
git switch --no-track -c openpdfstudio/8206 upstream/chromium/8206   # the untracked plan files stay in the tree

# 4. Carry over the 8 fork-file commits, oldest first (none touches a PDFium file; none can conflict)
git cherry-pick ace16a13c 90e757735 2df7ed08a 386edf94f b3c71a86d 3bcb8fb52 5d1ee34f2 f31035304

# 5. Commit the plan (fork files only, named explicitly)
git add openpdfstudio/tasks/E1-overview.md openpdfstudio/tasks/E1.1-docker-baseline-8206.md \
        openpdfstudio/tasks/E1.2-move-patch-commit.md openpdfstudio/tasks/E1.3-notes-after-036.md
git commit   # message "Add the E1 task plan to the fork notes", ending with the session's attribution line

# 6. Check the result
git log --oneline upstream/chromium/8206..HEAD          # 9 commits: the 8 above (new hashes) and the plan commit
git diff --stat upstream/chromium/8206 HEAD -- . ':(exclude)openpdfstudio' ':(exclude)CLAUDE.md'   # empty
git rev-parse --abbrev-ref --symbolic-full-name @{u}    # fails: no upstream
git status --short                                      # empty
git diff --stat 5d1ee34f2 HEAD -- openpdfstudio/tasks/owner-notes.md   # empty: the Tc/Tw record as on origin 8100
```

The 8 fork-file commits, in order (all on `openpdfstudio/8100`; `f31035304` is local only):

1. `ace16a13c` Add the Open PDF Studio fork notes
2. `90e757735` Add the Tc/Tw task plan to the fork notes
3. `2df7ed08a` Add a local Docker test build for the fork (task 1)
4. `386edf94f` Record task 2 of the Tc/Tw plan in the fork notes
5. `b3c71a86d` Record the Tc/Tw patch in the fork notes (task 3)
6. `3bcb8fb52` Finish the Tc/Tw task run in the fork notes
7. `5d1ee34f2` Fix the open low findings from the Tc/Tw task run
8. `f31035304` Add the epic briefs for moving the patch to 8206 and packaging it

Not cherry-picked: `f476d5c3a`, the patch; E1.2 carries it over. The cherry-picks keep each commit's author, date and
message. After them the fork files on 8206 are those of local 8100 (the notes still describe 8100 and `f476d5c3a`
until E1.3).

**Rollback** if the preparation stops halfway: `git cherry-pick --abort` if a cherry-pick is in progress,
`git switch openpdfstudio/8100`, `git branch -D openpdfstudio/8206` (it is only local at that point), and report to the
owner. The plan files stay untracked on 8100.

## Starting the run

Before starting: the branch is `openpdfstudio/8206`, `openpdfstudio/tasks/.planning-E1/` is gone and
`git status --short` prints nothing (step 6 above). Otherwise the preflight finds untracked files that no resumed run
explains, and E1.1's `git add -A` would commit them and push them to `origin`.

Start `/implement-tasks` on `openpdfstudio/8206` with this scope. The orchestrator starts E1.1 right after the
preflight, so the notes-file rule, the check and the `[note]` lines must be in the scope:

```
/implement-tasks E1.1-E1.3 in openpdfstudio/tasks/ (E1-overview.md), starting on the branch openpdfstudio/8206
(prepared as E1-overview.md "Before /implement-tasks" describes), in support of
openpdfstudio/tasks/E1-move-patch-to-8206.md, openpdfstudio/README.md and
C:\Projects\open-pdf-studio\tasks\roadmap.md ("Patched PDFium", epic 035).
Context files: CLAUDE.md, openpdfstudio/tasks/E1-move-patch-to-8206.md, openpdfstudio/README.md,
C:\Projects\open-pdf-studio\tasks\roadmap.md (not owner-notes.md, owner-notes-E1.md or E1-overview.md).
Notes file: openpdfstudio/tasks/owner-notes-E1.md. For this whole run it replaces the skill's default
<task dir>/owner-notes.md: create, read and write only this file (Progress table, [note] lines, Blocking and Summary
sections), and pass it as "Notes file:" to every task owner. Never open or write openpdfstudio/tasks/owner-notes.md;
it is the Tc/Tw run's record, its Progress table is not this run's, and it stays untouched.
Push openpdfstudio/8206 to origin after each task (the first push with git push -u origin HEAD); never push to
upstream and never push openpdfstudio/8100.
Right after the preflight creates the notes file, and before starting E1.1's owner: check that
openpdfstudio/tasks/owner-notes-E1.md exists and that git status --short -- openpdfstudio/tasks/owner-notes.md prints
nothing; if either fails, stop and tell the owner. Then add these lines word for word to the notes file, each under
its task's section (create "## Task E1.1", "## Task E1.2" and "## Task E1.3" if needed).
Under "## Task E1.1":
- [note] Where to start: for this task, "uncommitted changes" means only changes to openpdfstudio/test.sh or openpdfstudio/building.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with neither of those two changed and no review files, go to step 1.
- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/, or git status --short -- openpdfstudio/tasks/owner-notes.md prints anything, do not commit; report STATUS: blocked.
Under "## Task E1.2":
- [note] Where to start: for this task, "uncommitted changes" means only a HEAD commit whose subject (git log -1 --format=%s) is "Write Tc and Tw when generating text object content", or a change (staged or not) to a file outside openpdfstudio/ while git log --format=%s upstream/chromium/8206..HEAD has a line with that subject. A change outside openpdfstudio/ without that commit is a half-applied cherry-pick from a block: go to step 1, which restores it. The notes file and other files under openpdfstudio/ are not this task's work, so with none of those and no review files, go to step 1.
- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/, or git log --format=%s upstream/chromium/8206..HEAD has no line "Write Tc and Tw when generating text object content", or git status --short -- openpdfstudio/tasks/owner-notes.md prints anything, do not commit; report STATUS: blocked.
Under "## Task E1.3":
- [note] Where to start: for this task, "uncommitted changes" means only changes to CLAUDE.md, openpdfstudio/README.md, openpdfstudio/patches.md, openpdfstudio/updating.md or openpdfstudio/building.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with none of those five changed and no review files, go to step 1.
- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/ other than CLAUDE.md, or git status --short -- openpdfstudio/tasks/owner-notes.md prints anything, do not commit; report STATUS: blocked.
```

Why the lines: whenever a task's owner runs "Where to start", `git status --short` shows at least the notes file
(created by the preflight, then edited for the Progress table), which it would otherwise read as the task's own work
and go to the review instead of the implementation. Each line says which changes count as that task's work; a resumed
run still continues where it left off. The "Before step 6" lines are the safety net: for every task, the run stops
before it commits and pushes if a file outside the task's area is changed or if the Tc/Tw record `owner-notes.md` was
touched (D4); for E1.2 also if a PDFium file is left uncommitted or the patch commit is missing.

Whoever starts the run (the owner, or Claude) checks once after the preflight, before E1.1's commit:
`openpdfstudio/tasks/owner-notes-E1.md` exists and has the Progress rows and the `[note]` lines, and
`git status --short -- openpdfstudio/tasks/owner-notes.md` prints nothing. If the run was started without the lines,
or wrote its Progress table into `owner-notes.md`, stop it, restore `owner-notes.md` with
`git checkout HEAD -- openpdfstudio/tasks/owner-notes.md`, add the lines to `owner-notes-E1.md`, and start it again.

## After the run

Run in Git Bash at the repository root, on `openpdfstudio/8206`, once the run's Summary is committed:

```bash
git status -sb                                          # first line has no [ahead ...]; nothing else listed
git ls-remote origin refs/heads/openpdfstudio/8206      # the hash of git rev-parse HEAD (epic: 8206 is pushed)
git ls-remote origin refs/heads/openpdfstudio/8100      # starts with 5d1ee34f2 (epic D3)
git diff --stat 5d1ee34f2 HEAD -- openpdfstudio/tasks/owner-notes.md   # empty (D4)
git log --format='%h %s' upstream/chromium/8206..HEAD -- . ':(exclude)openpdfstudio' ':(exclude)CLAUDE.md'
                                                        # exactly one line: the patch commit
```

If the branch is ahead of `origin` (a push failed during the run, which the run only notes), push it with
`git push origin HEAD` and run the checks again.

## Decisions

From the epic (owner, 2026-12-11):

- Epic D1: Branch: `chromium/8206`, the newest pdfium-binaries release and the branch the app's bindings and tests
  were verified on in 036.12. Not `chromium/8195` (Chrome 160 stable), and not the newest branch on the day the work
  starts.
- Epic D2: Same patch, same tests. The commit does on 8206 what it does on 8100: `Tc`/`Tw` in `ProcessText` when
  non-zero, the unconditional `0 Tc 0 Tw 100 Tz 0 Ts` reset in `ProcessDefaultGraphics` (the owner's ruling in the
  Tc/Tw run, task 2), and the four unit tests. No new function and no other patch.
- Epic D3: Keep `openpdfstudio/8100` on `origin`, as `README.md` "Branches" asks.

From the planning (owner, 2026-12-11, `/plan-tasks`):

- D1: Who creates `openpdfstudio/8206` and switches to it (/implement-tasks never switches branches), and how do the
  commits get there? → Option A, but Claude does the preparation, not the owner: in the planning session, after the
  plan is written, Claude creates `openpdfstudio/8206` from `upstream/chromium/8206` (with `--no-track`),
  cherry-picks the fork-file commits and commits the plan, so /implement-tasks can start directly on
  `openpdfstudio/8206`. The patch itself, with its conflict resolution, stays in the run (E1.2). All tasks run on
  `openpdfstudio/8206`.
- D2: May E1.2's worker make and amend the patch commit itself, as Tc/Tw decision D5 allowed? → Yes, as D5: for E1.2
  only, in implement and fix mode, the worker may run `git cherry-pick --no-commit f476d5c3a`, stage the changed PDFium
  files by name, make the patch commit, amend it while `git branch -r --contains HEAD` is empty, and use
  `git checkout upstream/chromium/8206 -- <file>` / `git checkout HEAD -- <file>` for the check that the tests fail
  without the patch. The task file quotes the exception, and the scope adds the "Before step 6" safety line from the
  Tc/Tw run.
- D3: May the run push `openpdfstudio/8206` to `origin` after each task (first push with `git push -u origin HEAD`)?
  → Yes, after each task. `upstream` and `openpdfstudio/8100` are never pushed.
- D4: Which notes file does this run use? → `openpdfstudio/tasks/owner-notes-E1.md`, named in the run's scope. The
  Tc/Tw file `owner-notes.md` stays untouched; E2 can use `owner-notes-E2.md` the same way.

Carried over from the Tc/Tw run (`owner-notes.md`, task 2 ruling), and applied by epic D2: the reset is intended and
stays unconditional; expected sizes are updated inside the patch commit with the reason in its message; "any further
failure caused by the reset is to be fixed the same way and named in the notes".

## Assumptions

- **Google's four `GenerateContent*` tests are updated in the patch commit.** `8952e43dc` (on 8206, not on 8100)
  added `GenerateContentWrapsStreamWithoutLeadingSave`, `GenerateContentBalancesUnmatchedSaves`,
  `GenerateContentBalancesUnmatchedSavesWithCTM` and `GenerateContentRemovesStreamAndAddsNewObject`, whose six
  expected strings contain the stream start without the reset. The behaviour is the same as on 8100, so this follows
  epic D2 and the Tc/Tw ruling above, and the epic's "stop and ask" risk does not apply. The commit message names
  them in a fourth paragraph. Cost: six changed lines in Google's test file, which Google is still editing
  (`TODO(crbug.com/578639452)`), so the next move will likely conflict there.
- **The unit test conflict is resolved by rebuilding the file**, not by editing markers: 8206's file with the patch's
  helper (5 lines) and its four tests (192 lines, byte for byte from `f476d5c3a`) inserted after Google's new
  `ProcessTextWithUnsupportedType3Font`. Checked by the planner on a scratch copy: 197 lines added, 0 removed, 18
  tests; the generator and the save test merge cleanly with exactly the patch's lines.
- **Fork-file history is kept** (the epic leaves keep-or-squash to the planner): the 8 fork-file commits are
  cherry-picked as they are. They cannot conflict, so this costs nothing, and each still touches only fork files.
- **The patch commit comes after the fork-file commits on 8206** (on 8100 it is the fourth commit). `README.md` allows
  the two kinds of commit in any order, and the patch stays cherry-pickable on its own.
- **One Docker volume, cleaned on a `DEPS` change** (the epic lets the planner pick): `test.sh` already re-syncs when
  `DEPS` differs; E1.1 adds removing `out/Release` then. A volume per branch would cost 8.5 GB each; switching releases
  is rare and a clean build takes minutes. If the sync fails in the old volume, E1.1 removes the volume (a cache) and
  records it.
- **The sizes are re-measured, not assumed**: the trial merge gives `5017u`/`4467u` and 8206's base values are still
  `5004u`/`4454u`, so the expected outcome is that they pass as they are; E1.2 sets whatever the build measures.
- **The patch commit is made fresh** by E1.2's worker, with the local user as author and the session's attribution
  line, not the `Claude Sonnet 5.5` line of `f476d5c3a`.
- **The revert check uses `upstream/chromium/8206`** (D2), not `HEAD~1`, so it does not depend on the previous
  commit; it also expects the four `GenerateContent*` tests and the two size tests to fail without the patch.
- **The preparation's fetch is the epic's step 1** (D1 puts it in the planning session). The `upstream` remote does
  fetch every branch by default (refspec `+refs/heads/*:refs/remotes/upstream/*`, contrary to the epic's wording); the
  explicit refspec is still used because it fetches only what is needed, and E1.3 corrects `updating.md`. Commits
  Google adds to `chromium/8206` after the preparation are not taken in by this run. If the fetch brings commits that
  touch the patch's three files, the preparation stops (E1.2's line numbers are for `9469fd74d`).
- **Local `openpdfstudio/8100` is left as it is** (one commit, `f31035304`, ahead of `origin`); the epic's check "8100
  is the same locally and on `origin`" becomes "`origin/openpdfstudio/8100` is `5d1ee34f2`". Nothing in this work
  pushes 8100.
- **The preparation names its commits explicitly** (eight hashes), after checking that `git rev-list` gives the same
  list, and adds the four plan files by name, so `.planning-E1/` is never committed.
- **The "Before step 6" line for E1.2 is stronger than the Tc/Tw one**: it also blocks when no patch commit is in
  `upstream/chromium/8206..HEAD`, so 8206 cannot be pushed without the patch unnoticed.
- **D4 is enforced in the scope, not only named there**: the skill's preflight defaults to `<task dir>/owner-notes.md`
  and would read the Tc/Tw run's Progress table there, so the scope says that `owner-notes-E1.md` replaces the default
  for the whole run, the orchestrator checks it after the preflight, every task's "Before step 6" line blocks if
  `owner-notes.md` changed, and E1.3 and "After the run" compare it with `5d1ee34f2`.
- **Evidence of E1.1's runs goes into the notes file**: the worker copies the key lines of its two `test.sh` logs
  under `## Task E1.1`, because the reviewer cannot read the worker's scratchpad and a second run no longer prints the
  `DEPS changed` line.
- **Notes sections are "## Task E1.1" to "## Task E1.3"**, the orchestrator's "## Task <ID>" form.
- **Recorder messages** for the run's fork-file commits: "Add the chromium/8206 test baseline to the fork notes (task
  E1.1)", "Record task E1.2 of the 8206 move in the fork notes", "Update the fork notes for chromium/8206 and the app
  after 036 (task E1.3)". None reuses the patch's subject.
- **`patches.md` keeps giving line numbers for the unpatched release** (now `chromium/8206`), as it did for 8100;
  its status line adds the patched positions on `openpdfstudio/8206`.
- **`CLAUDE.md` changes only in the rule the epic names**; nothing on `test.sh` is added there, as in the Tc/Tw run.
- **`building.md` "Build", "Package" and "Use in the app" stay as they are** (E2 rewrites them); E1.3 adds a sentence
  in the first paragraph saying they still describe 8100.
- **Long runs**: workers run `test.sh` in the background and wait for `test.sh: done, exit <code>` with `Monitor`.
- **The epic files `E1-move-patch-to-8206.md` and `E2-build-and-package.md` are not changed** by the tasks.
