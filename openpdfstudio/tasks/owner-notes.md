# Owner notes

Scope: Tasks 1-3 in openpdfstudio/tasks/ (overview-tc-tw.md), in support of openpdfstudio/patches.md section 1, openpdfstudio/README.md and C:\Projects\open-pdf-studio\tasks\roadmap.md ("Patched PDFium", epic 035).
Branch: openpdfstudio/8100

## Progress

| Task | Status | Commit | Review rounds |
|---|---|---|---|
| 1 | done | | 1 |
| 2 | pending | | |
| 3 | pending | | |

## Task 1

<!-- One section per task. Entries start with [assumption], [ambiguity], [disagreement], [ruling], [open low] or [note]. -->
- [note] Where to start: for this task, "uncommitted changes" means only changes to openpdfstudio/test.sh, openpdfstudio/building.md or openpdfstudio/README.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with none of those three changed and no review files, go to step 1.
- [assumption] Added `locales` and `locale-gen da_DK.UTF-8` to the image: the embedder test FPDFTransformEmbedderTest.TransFormWithClipAndSaveWithLocale crashed (exit 133) without that locale. The first run (before the fix) took 16:19-16:24; baseline from the rerun is all passing.
- [assumption] The format mode maps git-clang-format's exit code 1 (it changed lines) to exit 0; only 2 and above fail, so step 8's "exit 0" holds.
- [open low] F1: format mode accepts git-clang-format exit 1 even when it is a Python crash (openpdfstudio/test.sh)
- [open low] F2: edited line in "Local build (only when needed)" is 124 characters, over 120 (openpdfstudio/building.md)
- [note] Recorded, awaiting commit.

## Task 2

- [note] Where to start: for this task, "uncommitted changes" means only a HEAD commit whose subject (git log -1 --format=%s) is "Write Tc and Tw when generating text object content", or a change to a file outside openpdfstudio/. The notes file and other files under openpdfstudio/ are not this task's work, so with neither of those and no review files, go to step 1.
- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/, do not commit; report STATUS: blocked.

## Task 3

- [note] Where to start: for this task, "uncommitted changes" means only a change to openpdfstudio/patches.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with patches.md unchanged and no review files, go to step 1.
