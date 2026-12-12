# Owner notes

Scope: E1.1-E1.3 in openpdfstudio/tasks/ (E1-overview.md), starting on the branch openpdfstudio/8206 (prepared as
E1-overview.md "Before /implement-tasks" describes), in support of openpdfstudio/tasks/E1-move-patch-to-8206.md,
openpdfstudio/README.md and C:\Projects\open-pdf-studio\tasks\roadmap.md ("Patched PDFium", epic 035). Context files:
CLAUDE.md, openpdfstudio/tasks/E1-move-patch-to-8206.md, openpdfstudio/README.md,
C:\Projects\open-pdf-studio\tasks\roadmap.md. Notes file: openpdfstudio/tasks/owner-notes-E1.md (this file; it
replaces openpdfstudio/tasks/owner-notes.md for this run, which stays untouched). Push openpdfstudio/8206 to origin
after each task; never push to upstream and never push openpdfstudio/8100.
Branch: openpdfstudio/8206

## Summary

- E1.1 done, 45feba978: plain 8206 baseline, pdfium_unittests 1266 and pdfium_embeddertests 911 passed; 1 review round, no findings.
- E1.2 done, patch 8d22d401f "Write Tc and Tw when generating text object content", notes a4b38cad9: 1270 unit and 911 embedder tests passed; the revert check failed exactly the 10 expected tests; 1 review round, no findings.
- E1.3 done, b2852da49: CLAUDE.md, README, patches, updating and building notes updated for 8206 and the app after 036; 1 review round, no findings.

Open items for the owner:
- E1.1's task owner found Docker Desktop not running and started it itself before the full test run.
- openpdfstudio/8206 already tracked origin/openpdfstudio/8206 (at 4ab56ecde) before the run, so every push was a plain fast-forward push; nothing went to upstream or openpdfstudio/8100.
- No open low findings, disagreements or rulings.
- openpdfstudio/tasks/owner-notes.md was not opened or changed.

## Progress

| Task | Status | Commit | Review rounds |
|---|---|---|---|
| E1.1 | done | 45feba978 | 1 |
| E1.2 | done | 8d22d401f (patch), a4b38cad9 (notes) | 1 |
| E1.3 | done | b2852da49 | 1 |

## Task E1.1

<!-- One section per task. Entries start with [assumption], [ambiguity], [disagreement], [ruling], [open low] or [note]. -->

- [note] Where to start: for this task, "uncommitted changes" means only changes to openpdfstudio/test.sh or openpdfstudio/building.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with neither of those two changed and no review files, go to step 1.
- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/, or git status --short -- openpdfstudio/tasks/owner-notes.md prints anything, do not commit; report STATUS: blocked.
- [assumption] Docker Desktop was not running at the first attempt (the daemon pipe was missing), so I started it with its executable and ran the full run again; the log of the full run is the second attempt.
- [note] Full run on 8206 (no filter), 2026-12-12 00:43 to 00:54:
  test.sh: DEPS changed, syncing and building from a clean out/Release
  [  PASSED  ] 1266 tests.
  [  PASSED  ] 911 tests.
  ===== Summary =====
  pdfium_unittests exit 0
  pdfium_embeddertests exit 0
  test.sh: done, exit 0
- [note] Filtered run on 8206 ('CPDFPageContentGeneratorTest.*:FPDFSaveWithFontSubsetEmbedderTest.*'):
  no DEPS changed line (grep -c 'DEPS changed' <log> printed 0)
  [  PASSED  ] 14 tests.
  [  PASSED  ] 4 tests.
  test.sh: done, exit 0
- [note] CPDFPageContentGeneratorTest has 14 tests and FPDFSaveWithFontSubsetEmbedderTest 4 on 8206.
- [note] Recorded; committed in 45feba978.


## Task E1.2

- [note] Where to start: for this task, "uncommitted changes" means only a HEAD commit whose subject (git log -1 --format=%s) is "Write Tc and Tw when generating text object content", or a change (staged or not) to a file outside openpdfstudio/ while git log --format=%s upstream/chromium/8206..HEAD has a line with that subject. A change outside openpdfstudio/ without that commit is a half-applied cherry-pick from a block: go to step 1, which restores it. The notes file and other files under openpdfstudio/ are not this task's work, so with none of those and no review files, go to step 1.
- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/, or git log --format=%s upstream/chromium/8206..HEAD has no line "Write Tc and Tw when generating text object content", or git status --short -- openpdfstudio/tasks/owner-notes.md prints anything, do not commit; report STATUS: blocked.
- [note] Patch commit: 8d22d401f Write Tc and Tw when generating text object content
- [note] clang-format only split the six updated GenerateContent* strings into adjacent literals; no line of the four carried-over tests or of the generator changed.
- [note] Revert check: with cpdf_pagecontentgenerator.cpp from upstream/chromium/8206, exactly 10 tests failed: the four new tests, the four GenerateContent* tests and SaveWithoutSubsetWithNewText/SaveWithSubsetWithNewText; the other 10 CPDFPageContentGeneratorTest tests and 2 other save tests passed. Generator restored from HEAD.
- [note] Full run on 8206 with the patch: pdfium_unittests 1270 passed (baseline 1266 + 4), pdfium_embeddertests 911 passed (baseline), test.sh: done, exit 0. No further reset-caused failure.
- [note] Recorded; committed in a4b38cad9.

## Task E1.3

- [note] Where to start: for this task, "uncommitted changes" means only changes to CLAUDE.md, openpdfstudio/README.md, openpdfstudio/patches.md, openpdfstudio/updating.md or openpdfstudio/building.md. The notes file and other files under openpdfstudio/tasks/ are not this task's work, so with none of those five changed and no review files, go to step 1.
- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/, other than CLAUDE.md, or git status --short -- openpdfstudio/tasks/owner-notes.md prints anything, do not commit; report STATUS: blocked.
- [note] Recorded; committed in b2852da49.
