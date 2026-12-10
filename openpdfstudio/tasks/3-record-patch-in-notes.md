---
id: 3
title: Record the patch in the fork notes
epic: openpdfstudio/patches.md (section 1)
depends_on: [2]
status: done
---

# 3 Record the patch in the fork notes

## Goal

`openpdfstudio/patches.md` is the fork's record of what it changes in PDFium and how each patch is tested; whoever
moves the fork to a new release (`openpdfstudio/updating.md`) or builds the binary for the app (epic 035) reads it.
Today section 1 describes the `Tc`/`Tw` patch as a proposal, does not know about the stream-start reset the owner
added (D2), and says `Tz` and `Ts` need nothing, which task 2 showed is only half true. After this task section 1
says what is on the branch, how it is tested, and its final commit message; the run commits it as a separate
fork-file commit.

## Context

- `openpdfstudio/patches.md`, written 2026-12-10, line numbers as of this task's planning:
  - Header line 3: "Written on 2026-12-10 from a reading of `chromium/8100` ... Line numbers are for `chromium/8100`."
  - Section 1, heading "1. Write `Tc` and `Tw` for rewritten text objects (needed)" (:6), with subsections
    `### The problem` (:8), `### The change` (:36, with the `ProcessText` snippet and "Points to check while writing
    it": Units, Scope, The order, `Tw` applies only to code 32), `### Tests` (:64), `### Commit message (PDFium style)`
    (:75, the four-line body without the reset paragraph, plus a note on the `Bug:` line).
  - "What the generator already keeps" (:21-29) lists kerning, horizontal scaling (`Tz`), text rise (`Ts`) and marked
    content as needing no patch.
  - Section `## Not needed` (:100-103): "`TJ` kerning, `Tz` and `Ts`: kept, see above."
  - Section 2 (optional patches) is out of scope and is not changed.
- What task 2 did (read the commit with `git log -1 --format='%H %s' -- core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp`
  and `git show --stat <commit>`):
  - `ProcessText` writes `<v> Tc ` and `<v> Tw ` after `Tr` when non-zero (the snippet already in patches.md).
  - `ProcessDefaultGraphics`, which starts every stream that `GenerateContent()` regenerates or adds, now writes
    `0 0 0 RG 0 0 0 rg 1 w 0 J 0 j 0 Tc 0 Tw 100 Tz 0 Ts` before the default `gs`. Reason: a page's earlier, untouched
    content streams are not wrapped in `q ... Q`, so they can leave `Tc`, `Tw`, `Tz` or `Ts` set for the next stream;
    and since the parser folds `Tz` into the text matrix and `Ts` into the text position, the `Tm` that `ProcessText`
    writes already contains them, so inherited values would be applied a second time.
  - Four new unit tests in `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`:
    `ProcessTextWithCharAndWordSpace` (operators and number format, one or both values),
    `ProcessDefaultGraphicsResetsTextState` (exact output of the stream start),
    `TextStateRoundTrip` (write and re-parse with `150 Tz`, a scaled `Tm`, `4 Ts`, `3 Tc`, `5 Tw`: same spacing and
    same bounding box; a second object without spacing in the same stream stays without),
    `NewStreamDoesNotInheritTextState` (an untouched stream leaving `3 Tc 5 Tw 150 Tz 4 Ts`, then a new stream: its
    text has none of the four). The existing `ProcessText` and `ProcessStandardText` pass unchanged.
  - The commit message has the extra paragraph on the reset (see the commit).
- Task 1 added `openpdfstudio/test.sh` and the section "Local test build in Docker" in `openpdfstudio/building.md`
  (with the baseline of failing tests). Verification of the patch was:
  `bash openpdfstudio/test.sh 'CPDFPageContentGeneratorTest.*'` and a full `bash openpdfstudio/test.sh`.
- **D2 (owner):** reset at stream start, and reset Tz and Ts there as well: add "0 Tc 0 Tw 100 Tz 0 Ts" to
  ProcessDefaultGraphics, with a test that each of the four is reset. Text objects still get `Tc`/`Tw` written in
  ProcessText when non-zero.
- **D3 (owner):** fork-file commits are separate from the patch commit, in any order.
- **D4 (owner):** the `/implement-tasks` run may push `openpdfstudio/8100` to `origin` after each task; `upstream` is
  never pushed.
- **How the run commits this task.** The tasks are run by `/implement-tasks`. You (the worker) leave your change
  uncommitted and do not push. The reviewer reviews the uncommitted change (`git diff`). After the review, the run
  records this task file and commits everything with `git add -A` as one fork-file commit, with the message "Record
  the Tc/Tw patch in the fork notes (task 3)" (the recorder returns this message; it names the task, as the
  recorder's rules ask), and pushes `openpdfstudio/8100` to `origin` (D4). So nothing outside `openpdfstudio/` may be changed when you finish.
- The history before this task, from `git log --oneline upstream/chromium/8100..HEAD` (newest first): the run's
  fork-file commit of task 2 `Record task 2 of the Tc/Tw plan in the fork notes` (recorded task file, notes), the
  patch commit `Write Tc and Tw when generating text object content` (the only commit with that subject; task 2's
  section of the notes file also names it in a `[note] Patch commit: ...` line), the run's fork-file commit of task 1
  `Add a local Docker test build for the fork (task 1)` (adds `openpdfstudio/test.sh`), normally the fork-file commit
  of the plan `Add the Tc/Tw task plan to the fork notes` (the task files), and the fork-notes commit `ace16a13c`.
  The run's recorder writes the fork-file subjects, so their wording may differ slightly; step 9 checks the history
  by content (which commit adds `test.sh`, which is the patch), not by these subjects.
- Write in the existing style of patches.md: short English sentences, paths and code in backticks, dates as
  YYYY-MM-DD. Do not reflow paragraphs you do not change.

## Plan

1. Get the patch commit's short hash and subject (see Context), and the date of today.
2. `openpdfstudio/patches.md` header (line 3): append "Updated on <today> when patch 1 was committed." Keep the rest.
3. Section 1 heading: keep the title; directly below it add a short status paragraph: "**Status:** on
   `openpdfstudio/8100` as commit `<short hash>` (<today>), with unit tests; not offered upstream." plus one sentence
   that the app side (turning on `Character_and_word_spacing_survive_content_rewrites`, the 031 spike) is app epic 035.
4. "What the generator already keeps": in the `Tz` and `Ts` bullets add that they are kept only if the stream where
   the object is written starts with `100 Tz` and `0 Ts`, which the patch ensures (see "The change").
5. "The change": after the existing `ProcessText` snippet, add a paragraph and snippet for the second part: in
   `ProcessDefaultGraphics`, the stream-start reset `0 Tc 0 Tw 100 Tz 0 Ts` (show the changed statement as in the
   commit), with the reason from the Context, and that `ProcessPageObjects` (forms, annotation appearances) is
   unchanged because those streams start from their own default state. Rewrite the "Scope" point so it says both
   things: each object is in its own `q ... Q`, so a value does not leak to the next object in the stream; and values
   left by earlier untouched streams are cleared by the reset. Add a point: text state a regenerated stream used to
   leave for later untouched streams is not kept (the stream is wrapped in `q ... Q`, as for colours and line width);
   not fixed.
6. "Tests": replace the proposal in "PDFium's unit test" with the four tests by name, one line each, as in the
   Context, and the commands `bash openpdfstudio/test.sh 'CPDFPageContentGeneratorTest.*'` and
   `bash openpdfstudio/test.sh` (see `building.md`). Keep the embedder-test sentence ("If upstream asks for it ...")
   and the "In the app" bullet unchanged.
7. "Commit message (PDFium style)": replace the block with the commit's actual message (summary and both body
   paragraphs, without the attribution line), copied from `git log -1 --format=%B <hash>`. Keep the `Bug:` sentence.
8. "Not needed": change the bullet to: `TJ` kerning needs nothing; `Tz` and `Ts` need no writing of their own, because
   they are in `Tm`, but the stream-start reset of patch 1 is what keeps them right.
9. Check: `git diff --stat` lists only `openpdfstudio/patches.md` (the notes file `openpdfstudio/tasks/owner-notes.md`
   may also have changes); section 2 is unchanged. No build is needed (documentation only). Run
   `git log --oneline upstream/chromium/8100..HEAD` and check it lists, oldest to newest, the fork-notes commit
   `ace16a13c`, a commit that adds `openpdfstudio/test.sh` (task 1), and the patch commit, with only fork-file commits
   between them.
10. Do not commit and do not push: the run commits this as one fork-file commit with the message "Record the Tc/Tw
    patch in the fork notes (task 3)" and pushes it (see "How the run commits this task").

## Acceptance criteria

- [x] Section 1 of `openpdfstudio/patches.md` names the patch commit by its short hash and date and says it is not
      offered upstream.
- [x] "The change" describes both parts (`Tc`/`Tw` in `ProcessText`; `0 Tc 0 Tw 100 Tz 0 Ts` in
      `ProcessDefaultGraphics`) with the reason for the reset.
- [x] "Tests" names the four unit tests and the `test.sh` commands.
- [x] "Commit message" is identical to the patch commit's message body (without the attribution line).
- [x] "What the generator already keeps" and "Not needed" no longer say that `Tz` and `Ts` need nothing at all; they
      point to the reset.
- [x] Section 2 and the other fork files are unchanged.
- [x] When the worker finishes, the change is uncommitted, `git status --short` shows changes only under
      `openpdfstudio/` and the only changed file outside `openpdfstudio/tasks/` is `openpdfstudio/patches.md`; the
      worker made no commit and no push.
- [x] Build and tests pass: no code changed in this task, so nothing to build; `git log --oneline
      upstream/chromium/8100..HEAD` shows the fork-notes commit, task 1's commit and the patch commit in that order
      (only fork-file commits between them).

## Out of scope

- Changes to the patch or its tests (task 2), to `building.md` or `README.md` (task 1), or to `CLAUDE.md`.
- The app's `tasks/roadmap.md` and anything in `C:\Projects\open-pdf-studio` (app epic 035).
- Offering the patch upstream, filing a bug; committing and pushing (done by the run, D4); pushing to `upstream`
  (never).

## What was done

Only `openpdfstudio/patches.md` changed (plus the notes file); no code, no build. The patch commit named is
`f476d5c3a Write Tc and Tw when generating text object content`; the history from `upstream/chromium/8100` is
`ace16a13c` (fork notes), `90e757735` (task plan), `2df7ed08a` (adds `openpdfstudio/test.sh`), `f476d5c3a` (patch),
`386edf94f` (task 2 record), so only fork-file commits lie between them.

- Header: "Updated on 2026-12-10 when patch 1 was committed."
- Section 1: a status paragraph under the heading (commit `f476d5c3a`, 2026-12-10, with unit tests, not offered
  upstream; the app side is app epic 035).
- "What the generator already keeps": the `Tz` and `Ts` bullets say they are kept only if the stream starts with
  `100 Tz` / `0 Ts`, which the patch ensures.
- "The change": a paragraph and snippet for the stream-start reset in `ProcessDefaultGraphics` (the committed
  statement), the reason, and that `ProcessPageObjects` is unchanged. "Scope" now names both the per-object `q ... Q`
  and the reset; a new point "Text state left for later streams" records the unfixed case.
- "Tests": the four unit tests by name, the two `test.sh` commands, and a note on the two embedder saved-size changes
  (5017/4467) made in the patch commit. The embedder-test sentence and the "In the app" bullet are kept.
- "Commit message (PDFium style)": the commit's actual message without the attribution line; the `Bug:` sentence is
  kept.
- "Not needed": `TJ` kerning needs nothing; `Tz` and `Ts` need no writing of their own, but the stream-start reset of
  patch 1 keeps them right.
- Section 2 and the other fork files are unchanged.

## Deviations

- Plan step 7 says "both body paragraphs", but the commit message has three (the third explains the two updated
  embedder sizes, from task 2's owner ruling). All three are copied, as the acceptance criterion asks for an identical
  message.
- The "Tests" section also notes the two embedder saved-size changes, which the plan did not ask for; they are part of
  the patch commit and its message.

## Review

One review round. All acceptance criteria met; the commit message was checked by diff against
`git log -1 --format=%B f476d5c3a`. One low finding (F1) left open, see below.

## Open items

- F1 (low): some proposal wording remains in "The change" of `openpdfstudio/patches.md` (for example "In
  `ProcessText`, after the `Tr` line (:1000), write ..." and "Points to check while writing it:", with "Confirm with a
  text object that has a scaled `Tm` ..."). It could be put in the past tense ("Points checked:"), noting that
  `TextStateRoundTrip` confirms the units. The plan did not ask for it; optional.
