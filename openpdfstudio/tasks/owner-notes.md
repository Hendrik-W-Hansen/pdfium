# Owner notes

Scope: Tasks 1-3 in openpdfstudio/tasks/ (overview-tc-tw.md), in support of openpdfstudio/patches.md section 1, openpdfstudio/README.md and C:\Projects\open-pdf-studio\tasks\roadmap.md ("Patched PDFium", epic 035).
Branch: openpdfstudio/8100

## Summary

- Task 1 (local Docker test build): done, 2df7ed08a, 1 review round.
- Task 2 (write Tc and Tw): done, patch f476d5c3a, 1 review round; fork notes in 386edf94f.
- Task 3 (record the patch in patches.md): done, b3c71a86d, 1 review round.

Open items for the owner:

- Task 1 assumptions: the image also installs the da_DK.UTF-8 locale (one embedder test crashed without it), and format mode treats git-clang-format exit 1 as success.
- Task 2 ruling: the unconditional "0 Tc 0 Tw 100 Tz 0 Ts" reset stays; the two save-size tests were updated to 5017 and 4467 (measured on Linux) in the patch commit. The full embedder suite passed with no other test affected.
- Open low findings (all fixed after the run, on 2026-12-10): task 1 F1 (format mode also accepts exit 1 from a Python crash, test.sh), task 1 F2 (a 124-character line in building.md), task 3 F1 (proposal wording left in "The change" in patches.md).
- Task 1's owner removed three stray lines from another project from the notes before committing; the owner's own notes are intact.
- All commits are pushed to origin/openpdfstudio/8100.

## Progress

| Task | Status | Commit | Review rounds |
|---|---|---|---|
| 1 | done | 2df7ed08a | 1 |
| 2 | done | f476d5c3a | 1 |
| 3 | done | b3c71a86d | 1 |

## Task 1

<!-- One section per task. Entries start with [assumption], [ambiguity], [disagreement], [ruling], [open low] or [note]. -->
- [note] Where to start: for this task, "uncommitted changes" means only changes to openpdfstudio/test.sh, openpdfstudio/building.md or openpdfstudio/README.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with none of those three changed and no review files, go to step 1.
- [assumption] Added `locales` and `locale-gen da_DK.UTF-8` to the image: the embedder test FPDFTransformEmbedderTest.TransFormWithClipAndSaveWithLocale crashed (exit 133) without that locale. The first run (before the fix) took 16:19-16:24; baseline from the rerun is all passing.
- [assumption] The format mode maps git-clang-format's exit code 1 (it changed lines) to exit 0; only 2 and above fail, so step 8's "exit 0" holds.
- [note] Was open low: F1: format mode accepts git-clang-format exit 1 even when it is a Python crash (openpdfstudio/test.sh) (fixed on 2026-12-10 after the run: exit 1 with a Python traceback on stderr now fails)
- [note] Was open low: F2: edited line in "Local build (only when needed)" is 124 characters, over 120 (openpdfstudio/building.md) (fixed on 2026-12-10 after the run)
- [note] Recorded, awaiting commit.
- [note] Orchestrator: task 1's owner reported removing "three stray lines from another project" from this section before committing; the owner's three [note] lines for tasks 1-3 were checked afterwards and are intact.

## Task 2

- [note] Where to start: for this task, "uncommitted changes" means only a HEAD commit whose subject (git log -1 --format=%s) is "Write Tc and Tw when generating text object content", or a change to a file outside openpdfstudio/. The notes file and other files under openpdfstudio/ are not this task's work, so with neither of those and no review files, go to step 1.
- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/, do not commit; report STATUS: blocked.
- [note] Patch commit: dabe5cbf1 Write Tc and Tw when generating text object content
- [disagreement] Step 12 blocked: the full run fails two embedder tests that are not in the baseline, both in fpdfsdk/fpdf_save_embeddertest.cpp (line 420 and the subset twin): FPDFSaveWithFontSubsetEmbedderTest.SaveWithoutSubsetWithNewText (expects saved size 5004, now 5017) and SaveWithSubsetWithNewText (expects 4454, now 4467). Both grow by 13 bytes. Cause: the page's regenerated content stream now starts with "0 Tc 0 Tw 100 Tz 0 Ts" after the default graphics state (the correct new output; the stream is compressed on save, hence 13 and not 22 bytes). Per step 12 I did not change the tests or their expected values; the sizes may differ per platform. Owner to decide on the new values (5017 and 4467 on Linux). unittests: 1137 pass; embedder: 881 of 883 pass; the four new tests fail without the patch and the 13 generator tests pass with it.
- [ruling] Owner, on the step 12 block: the extra bytes come from the reset in ProcessDefaultGraphics ("0 Tc 0 Tw 100 Tz 0 Ts"), which is intended and must stay unconditional; do not make it conditional. Update the two expected sizes (SaveWithoutSubsetWithNewText 5004 -> 5017, SaveWithSubsetWithNewText 4454 -> 4467) in fpdfsdk/fpdf_save_embeddertest.cpp inside the patch commit (amend dabe5cbf1, keep one commit), and say why in the commit message (the generated stream now resets Tc and Tw with the other text state, so saved files grow by 13 bytes). Then run the whole pdfium_embeddertests suite, not only these two tests, in case other tests compare saved sizes or whole streams; any further failure caused by the reset is to be fixed the same way and named in the notes. Then continue with the review steps as usual.

- [note] Ruling applied: expected sizes in fpdfsdk/fpdf_save_embeddertest.cpp changed to 5017 and 4467 and amended into the patch commit (now f476d5c3a). Full run: unittests 1137 pass, embedder 883 of 883 pass; no other test was affected by the reset.
- [note] Patch commit: f476d5c3a Write Tc and Tw when generating text object content
- [note] Recorded, awaiting commit.

## Task 3

- [note] Where to start: for this task, "uncommitted changes" means only a change to openpdfstudio/patches.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with patches.md unchanged and no review files, go to step 1.
- [note] Patch commit hash used in patches.md: f476d5c3a (history checked: ace16a13c, 2df7ed08a adds test.sh, f476d5c3a).
- [note] Was open low: F1: proposal wording left in "The change" ("write the two operators ...", "Points to check while writing it") (openpdfstudio/patches.md) (fixed on 2026-12-10 after the run: reworded as what the patch does)
- [note] Recorded, awaiting commit.
