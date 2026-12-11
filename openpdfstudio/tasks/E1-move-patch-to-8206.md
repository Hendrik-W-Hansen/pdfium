# Epic E1: move the Tc/Tw patch to `chromium/8206`

**Status: brief, ready for planning** (written 2026-12-11). Next: plan it into tasks `E1.*` in this folder. E2
(build and package) depends on it.

## Read first

- `CLAUDE.md` (the fork's rules: one PDFium-style commit per patch, fork files in their own commits, never push
  `upstream`).
- `openpdfstudio/README.md`, `patches.md` (section 1, the patch), `updating.md` ("Move to a new PDFium release"),
  `building.md` ("Local test build in Docker").
- In the app (`C:\Projects\open-pdf-studio`): `tasks/roadmap.md`, "Patched PDFium" and the 035 row, and
  `tasks/036-own-pdfium-bindings.md` ("PDFium 8206 (036.12)").

## Why

The patch (`f476d5c3a`, "Write Tc and Tw when generating text object content") is on `openpdfstudio/8100`, on top of
`chromium/8100`. The app no longer uses 8100: app epic 036 (done 2026-12-11) moved it to `chromium/8206`
(`bblanchon.PDFium.*` 161.0.8206, referenced directly) and replaced `PDFiumCore` with the app's own bindings. A binary
built from 8100 would take the app back two months and change PDFium's behaviour under it (036.12 found one change, in
how annotations are stored). The binary we ship must come from the branch the app was verified on, so the patch moves
to 8206 before anything is built (E2).

The problem is still upstream: on 2026-12-11 `ProcessText` in `core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp`
writes `Tm`, `Tf`, `Tr` and a `TJ` array but no `Tc`/`Tw` on `chromium/8206`, `chromium/8215` (the newest branch that
day) and `main`. The app's 032 move spike gives the same result on 8206 as on 8100 (83.84 → 56.84 pt for `3 Tc`).

## Intention

`openpdfstudio/8206` exists on `origin`, based on `upstream/chromium/8206`, with the same patch as one PDFium-style
commit that passes its unit tests and the whole unit and embedder suites in the Docker build, and the fork's notes
describe the fork as it is after app epic 036.

## The state today (checked 2026-12-11)

- `openpdfstudio/8100` (`5d1ee34f2`) holds 8 commits over `upstream/chromium/8100`: the patch `f476d5c3a` and 7
  fork-file commits (`ace16a13c`, `90e757735`, `2df7ed08a`, `386edf94f`, `b3c71a86d`, `3bcb8fb52`, `5d1ee34f2`).
- `upstream/chromium/8206` is `9469fd74d` (2026-12-04). It was fetched with an explicit refspec; the clone's
  `upstream` remote does not fetch every `chromium/*` branch by default.
- **The patch does not apply cleanly.** A trial merge of `f476d5c3a` onto `upstream/chromium/8206` stops on a conflict.
  Between 8100 and 8206 Google changed the three files the patch touches:
  `cpdf_pagecontentgenerator.cpp` (16 lines), `cpdf_pagecontentgenerator_unittest.cpp` (296 lines added) and
  `fpdfsdk/fpdf_save_embeddertest.cpp` (94 lines). The expected sizes in `SaveWithoutSubsetWithNewText` and
  `SaveWithSubsetWithNewText` (5004 → 5017 and 4454 → 4467 with the patch on 8100) may have other base values on
  8206.
- **The Docker volume `pdfium-build` was synced for 8100.** `test.sh` applies the working tree to a checkout in the
  volume. 8206 has a different `DEPS` (build tools, Clang, FreeType and so on), so the checkout in the volume needs a
  `gclient sync` for 8206. Whether `test.sh` does this when the branch changes has not been checked.
- **The fork's notes describe the app before 036.** `CLAUDE.md` ("No new public functions": "the C# bindings of
  `PDFiumCore`", "its own `[DllImport]`"), `README.md` ("Branches": `PDFiumCore` 157.0.8100; "Why": "through the
  `PDFiumCore` bindings"), `updating.md` ("Pick the build of the `PDFiumCore` version") and `building.md` ("How the app
  gets PDFium today", "Use in the app": an exclusion of `bblanchon.PDFium.Win32`) are out of date. Today the app calls
  PDFium through its own `[LibraryImport]` bindings in `OpenPdfStudio.Core/Pdfium/Native/`, and
  `Every_binding_is_exported` checks that the loaded binary exports each one. It references `bblanchon.PDFium.Win32`,
  `.Linux` and `.macOS` 161.0.8206 directly, and `Loaded_pdfium_is_the_expected_build` checks for `161.0.8206.0`.
- **8206 gets no later fixes.** It is a weekly branch that pdfium-binaries built, not a Chrome milestone branch (Chrome
  160 stable is `chromium/8195`). `updating.md` "Take in a fix on the same release" assumes that Google cherry-picks
  into our branch. For 8206 a fix arrives only by moving to a newer branch.

## Decisions (owner, 2026-12-11)

- **D1. Branch: `chromium/8206`,** the newest pdfium-binaries release and the branch the app's bindings and tests were
  verified on in 036.12. Not `chromium/8195` (Chrome 160 stable), and not the newest branch on the day the work starts.
- **D2. Same patch, same tests.** The commit does on 8206 what it does on 8100: `Tc`/`Tw` in `ProcessText` when
  non-zero, the unconditional `0 Tc 0 Tw 100 Tz 0 Ts` reset in `ProcessDefaultGraphics` (the owner's ruling in the
  Tc/Tw run, task 2), and the four unit tests. No new function and no other patch (see "Out of scope").
- **D3. Keep `openpdfstudio/8100`** on `origin`, as `README.md` "Branches" asks.

## Approach (for the planner to turn into tasks)

1. **Fetch the release branch.** The clone's `upstream` remote does not fetch every `chromium/*` branch, so fetch
   it explicitly with `git fetch upstream refs/heads/chromium/8206:refs/remotes/upstream/chromium/8206`. Then
   `git fetch origin` for the fork's own branches. Check that `upstream/chromium/8206` is still `9469fd74d`. If Google
   has added commits to it since 2026-12-04, they come along: list them
   (`git log --oneline 9469fd74d..upstream/chromium/8206`) and name them in `patches.md`. Check that
   `openpdfstudio/8100` is the same locally and on `origin` (`5d1ee34f2`).
2. **Docker build on 8206 without the patch.** Make `test.sh` work for 8206 (a `gclient sync` for 8206 in the volume,
   or a separate volume per branch: the planner reads `test.sh` and picks one), and record a baseline of the unit and
   embedder suites on plain `upstream/chromium/8206` in `building.md`, as was done for 8100.
3. **Move the commits.** `git switch -c openpdfstudio/8206 openpdfstudio/8100` and
   `git rebase --onto upstream/chromium/8206 upstream/chromium/8100` (`updating.md`). Resolve the conflicts so the
   patch does the same thing on the new code and its four unit tests sit with the new tests of 8206. Re-measure the two
   save sizes on 8206 and set them in the same commit, with the commit message's numbers updated. The fork-file
   commits come along as they are. The planner decides whether to keep the 7 fork-file commits as history or squash
   them into one on the new branch; the patch stays one commit either way.
4. **Test.** `bash openpdfstudio/test.sh 'CPDFPageContentGeneratorTest.*'`, then the whole suite. Everything passes
   that passed in the 8206 baseline. The four new tests fail without the patch.
5. **Update the notes** (fork-file commit): `README.md` ("Branches": 8206 is the current branch and 8100 is kept;
   "Why": the app's own bindings), `CLAUDE.md` (the rule on new public functions: an added export is one more
   `[LibraryImport]` line in the app, which `Every_binding_is_exported` checks, and still needs the owner's ruling),
   `patches.md` (status on 8206: commit, line numbers on 8206, the measured sizes), `updating.md` (pick the branch the
   app's `bblanchon.PDFium.*` or our own package is on, not `PDFiumCore`; fetching a `chromium/<build>` branch with an
   explicit refspec; that a weekly branch such as 8206 gets no cherry-picked fixes) and `building.md` (the 8206
   baseline and, only where it is wrong today, "How the app gets PDFium today"). E2 rewrites "Build", "Package" and
   "Use in the app" in `building.md`.
6. **Push** `openpdfstudio/8206` to `origin` (`git push -u origin openpdfstudio/8206`).

## Risks (check first)

- **The conflicts.** If Google rewrote `ProcessText` or `ProcessDefaultGraphics` between 8100 and 8206 (16 changed
  lines), the patch may need more than a mechanical fix. If the same behaviour cannot be kept with a small change, stop
  and ask the owner.
- **The Docker volume.** A `gclient sync` from 8100 to 8206 in the same volume may leave stale build outputs. A clean
  `out` directory or a new volume costs about 5 minutes and 8.5 GB (`building.md`).
- **New test failures on 8206 that are not ours.** The baseline (step 2) separates them from the patch's.

## Scope (definition of done)

- [ ] `upstream/chromium/8206` was fetched before the rebase, and any commits on it after `9469fd74d` are named in
      `patches.md`.
- [ ] `building.md` has the unit and embedder baseline of plain `chromium/8206` in the Docker build.
- [ ] `openpdfstudio/8206` is based on `upstream/chromium/8206` and has exactly one patch commit that touches only
      PDFium's files, in PDFium's style and with a PDFium-style message (sizes updated). The rest are fork-file commits.
- [ ] `git log --oneline upstream/chromium/8206..openpdfstudio/8206` lists only the fork's commits.
- [ ] The four tests (`ProcessTextWithCharAndWordSpace`, `ProcessDefaultGraphicsResetsTextState`,
      `TextStateRoundTrip`, `NewStreamDoesNotInheritTextState`) pass on 8206 and fail without the patch. The whole
      unit and embedder suites pass, apart from tests that also fail in the baseline.
- [ ] The notes (`CLAUDE.md`, `README.md`, `patches.md`, `updating.md`, `building.md`) describe the fork after
      app epic 036, with 8206 as the current branch.
- [ ] `openpdfstudio/8206` is pushed to `origin`. `openpdfstudio/8100` is unchanged on `origin`.

## Out of scope

- The build, the package and the pdfium-binaries fork: E2.
- The app: app epic 035 takes E2's package in.
- The optional patches in `patches.md` section 2 (a stamp's `/Name`, mark parameters as names) and writing shading
  objects and Type 3 text (found by app task 032.1). Each needs its own ruling.
- Offering the patch upstream. It stays an owner choice. It is cheaper after E1, because the patch is then on a
  recent branch.
