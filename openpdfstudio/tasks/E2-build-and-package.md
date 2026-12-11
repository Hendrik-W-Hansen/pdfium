# Epic E2: build the patched PDFium and package it for NuGet

**Status: brief, ready for planning** (written 2026-12-11). Depends on E1 (`openpdfstudio/8206` pushed). Next: plan
it into tasks `E2.*` in this folder. When it is done, the app's epic 035 takes the package in.

## Read first

- `CLAUDE.md` and `openpdfstudio/building.md` ("Build", "Package", "Use in the app": written on 2026-12-10, before app
  epic 036; this epic rewrites them).
- E1 (`E1-move-patch-to-8206.md`) for the branch.
- In the app (`C:\Projects\open-pdf-studio`): `tasks/roadmap.md`, "Patched PDFium" ("Fork and build", "Package and use
  in the app", "Checks"), and `OpenPdfStudio.Core/OpenPdfStudio.Core.csproj`.
- [bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) (MIT; its nuspecs say Apache-2.0),
  default branch `master`. It builds the binaries the app ships today.

## Why

The patch only helps once the app loads a binary built from it. Nothing builds one yet. `building.md` describes a plan,
and so far only the Linux test binaries have been built, locally in Docker, which is not something the app can ship.
The app gets PDFium from NuGet (`bblanchon.PDFium.Win32`, `.Linux` and `.macOS` 161.0.8206). So the patched PDFium has
to be built for each platform the app builds for, packed as a NuGet package and released somewhere the app's restore
can read it. That last part is the app's job (D3).

## Intention

A GitHub Actions run in our fork of pdfium-binaries builds `openpdfstudio/8206` for `win-x64`, `linux-x64` and
`mac-arm64` and packs a NuGet package version `161.0.8206.1` that has the three native libraries under `runtimes/`. A
check in that run shows the binary writes `Tc`/`Tw`. A GitHub release of the fork holds the package and the build
archives (with their licence files). `building.md` says how to repeat all of this for the next build or branch.

## The state today (checked 2026-12-11)

- **No fork of pdfium-binaries exists** under `Hendrik-W-Hansen` (the account has `pdfium` and `open-pdf-studio`, no
  `pdfium-binaries`).
- **How pdfium-binaries builds** (read on 2026-12-11; parts were read on 2026-12-09 for the app's roadmap):
  - `steps/02-checkout.sh` sets `PDFium_URL='https://pdfium.googlesource.com/pdfium.git'`, runs
    `gclient config --unmanaged "$PDFium_URL"` (with `checkout_configuration=minimal` when V8 is off) and
    `gclient sync -r "origin/${PDFium_BRANCH:-main}" --no-history --shallow`. The solution is named after the URL's
    last part, so `https://github.com/Hendrik-W-Hansen/pdfium.git` still gives a `pdfium` directory. `DEPS` still
    fetches the dependencies from Google.
  - `steps/` runs `00-environment.sh` … `10-pack.sh` in order. `03-patch.sh` applies pdfium-binaries' own patches
    (`patches/shared_library.patch`, `public_headers.patch`, `win/build.patch`, `win/resources.rc`, …). They applied
    to stock 8206, so they should apply to ours, since our patch touches none of their files. `09-test.sh` builds the
    C `example/` against the staged library and runs it where the host can. `10-pack.sh` writes
    `pdfium-<os>-<cpu>.tgz` from `staging/`. `08-licenses.sh` collects the licence files (the app's `licenses/`
    folder was taken from the win-x64 archive in 036.12).
  - Workflows: `build-one.yml` (one target, by hand), `build.yml`, `build-all.yml` (every target, then a `nuget` job on
    `windows-latest` that runs `nuget pack` on every `nuget/*.nuspec` with `version`, `branch`, `commit` and
    `releaseNotes` properties, uploads the `.nupkg` files and can push to nuget.org), `mac-univ.yml`, `patch.yml`
    (do the patches still apply to the newest branch) and `trigger.yml` (the weekly "Build all").
  - Nuspecs: `bblanchon.PDFium.Win32` (`runtimes/win-x64/native/pdfium.dll` and others, plus `build/` targets for
    .NET Framework and C++), `.Linux` (`runtimes/linux-x64/native/libpdfium.so` and others), `.macOS`
    (`runtimes/osx-arm64/native/libpdfium.dylib`, `osx-x64`). The meta package `bblanchon.PDFium` depends on all
    platform packages.
- **Versions.** The Windows build stamps the workflow's `version` into `pdfium.dll` (`patches/win/resources.rc`). The
  app's `Loaded_pdfium_is_the_expected_build` reads that file version (`161.0.8206.0` today).
- **The app** (after epic 036) references `bblanchon.PDFium.Win32`, `.Linux` and `.macOS` 161.0.8206 in
  `OpenPdfStudio.Core.csproj` and has no `nuget.config`. It builds `win-x64` and, in CI, `linux-x64` and `osx-arm64`.

## Decisions (owner, 2026-12-11)

- **D1. All three platforms now:** `win-x64`, `linux-x64` and `mac-arm64` (NuGet RID `osx-arm64`), so every platform
  the app builds gets the patched binary and the stock packages can go. No `win-x86`, `arm64` Windows, musl,
  Android, iOS or WASM. `enable_v8` stays false (no V8, no XFA, as today).
- **D2. Built from `openpdfstudio/8206`** (E1), version `161.0.8206.1`. The last number counts our builds of that
  branch: `.2` is a rebuild after a fix to `openpdfstudio/8206`, and a new branch starts again at `.1`.
- **D3. The package goes to a local feed in the app repository** (a folder named in the app's `nuget.config`, the
  `.nupkg` committed). No account, token or secret, locally or in the app's CI. This epic stops at a verified
  package released on GitHub. Adding it to the app's feed and changing the app is app epic 035.

## Approach (for the planner to turn into tasks)

1. **The fork (owner action).** Fork `bblanchon/pdfium-binaries` to `Hendrik-W-Hansen/pdfium-binaries` (public,
   because macOS runners are free only for public repositories), clone it next to this one (for example
   `C:\Projects\pdfium-binaries`) and turn Actions on. GitHub turns off scheduled workflows in a fork, so
   `trigger.yml` does not run until someone turns it on, and it stays off.
2. **Keep the fork's changes small and apart**, so changes from upstream pdfium-binaries can be merged later:
   - `02-checkout.sh`: take the URL from a variable (for example `PDFium_REPO_URL`), defaulting to Google's, instead of
     editing the constant. Our workflow sets it to this fork.
   - A new workflow of our own (for example `.github/workflows/openpdfstudio.yml`, run by hand with `branch` and
     `version` inputs). It builds the three targets through the same reusable workflow `build-all.yml` uses (the
     planner checks that it is `build.yml` with `workflow_call`), packs our nuspec and creates the release (step 4).
     The upstream workflows stay as they are.
   - Our nuspec in `nuget/` with its own id (D4) and the three native files, `README`, licence expression and
     `repository` element pointing at our fork, with no `build/` targets for .NET Framework, Mono or C++.
   - A short `CLAUDE.md` in that fork with the same kind of rules as this one: our files, what never to change, where
     the notes are (here, in `building.md`).
3. **Check the binary keeps `Tc`/`Tw`, in the run.** Add a small C check next to `example/` (or a second target in it)
   that opens a PDF with `3 Tc` and `5 Tw` text from the fork's test files, changes one text object (for example its
   fill colour), calls `FPDFPage_GenerateContent`, saves to memory and fails unless the saved content has the
   spacing. It runs on all three runners where `09-test.sh` can run programs on the host. A stock 8206 build fails
   it, which can be shown once with the stock branch as input. Also compare each library's export list with stock
   `bblanchon.PDFium.*` 161.0.8206.0. It must be the same set, since the patch adds no function.
4. **Release.** The workflow attaches the three `pdfium-<os>-<cpu>.tgz` archives (with licences and headers) and the
   `.nupkg` to a GitHub release of the fork, tagged for example `openpdfstudio/161.0.8206.1`, with the PDFium branch,
   the fork commit and the patch commit in the notes.
5. **Record** in `building.md` (fork-file commit, here): the build fork, the workflow and its inputs, how long a run
   takes per target, the release, the package's id, version and layout, the checks, and how to make the next build
   (`.2`) or move to a new branch. Rewrite "Use in the app" as a short hand-over to app epic 035: what it references,
   the version `Loaded_pdfium_is_the_expected_build` must expect (`161.0.8206.1`), and that the three
   `bblanchon.PDFium.*` references go without any exclusion.

## Risks (check first)

- **First build in the fork.** A full PDFium build per target on a GitHub runner takes a long time (unknown for these
  runners: record it), and the free runners' disk can run out. pdfium-binaries builds this way every week, so it
  works, but the first run in our fork proves it for our branch.
- **Checking out from GitHub instead of Googlesource.** `gclient sync -r origin/openpdfstudio/8206 --no-history
  --shallow` against our fork has not been tried. Try it first with `build-one.yml` for `linux-x64`, the cheapest
  target.
- **The check needs a PDF with `Tc`/`Tw`.** Make one in the check itself (`FPDFText_*` cannot set `Tc`, so write a
  small PDF as bytes) or copy one from PDFium's test files. The planner picks one.
- **Package layout.** A package with only `runtimes/<rid>/native/` and no `lib/` placeholder may warn (NU5127, NU5128)
  or restore oddly. Copy the placeholders bblanchon uses (`lib/native/_._`, `lib/netstandard2.0/_._`) unless a
  test restore shows they are not needed.

## Scope (definition of done)

- [ ] `Hendrik-W-Hansen/pdfium-binaries` exists. Its changes are the checkout variable, our workflow, our nuspec, the
      `Tc`/`Tw` check and its `CLAUDE.md`, and the upstream workflows and steps are otherwise unchanged.
- [ ] One run of our workflow on `openpdfstudio/8206` with version `161.0.8206.1` built `win-x64`, `linux-x64` and
      `mac-arm64`. The `Tc`/`Tw` check passed on all three, and the export lists match stock 161.0.8206.0.
- [ ] `pdfium.dll` has file version `161.0.8206.1`.
- [ ] A GitHub release of the fork holds the three archives and the package `161.0.8206.1`, with
      `runtimes/win-x64/native/pdfium.dll`, `runtimes/linux-x64/native/libpdfium.so` and
      `runtimes/osx-arm64/native/libpdfium.dylib`.
- [ ] A test restore of the package in a throwaway .NET project (not the app) puts the right native library in `bin`
      on Windows.
- [ ] `building.md` records the build, the times, the release, the checks and the steps for the next build, and hands
      over to app epic 035.

## Out of scope

- Moving the patch: E1.
- The app: the feed folder, `nuget.config`, the package reference, `ExpectedPdfiumVersion`, turning on
  `Character_and_word_spacing_survive_content_rewrites`, `THIRD-PARTY-NOTICES.md` and the installer inventory are app
  epic 035.
- Publishing to nuget.org or GitHub Packages (D3), signing the binaries, and platforms beyond D1.
- Scheduled builds. A build is started by hand for each new branch or fix.

## Questions for the owner (raise during planning)

- **D4. Package id and shape.** One package `OpenPdfStudio.PDFium` with the three RIDs (proposed: one file per version
  in the app's feed and one reference in the csproj), or three per-platform packages like bblanchon's
  (`OpenPdfStudio.PDFium.Win32`, `.Linux`, `.macOS`).
- Whether the release also keeps the `.tgz` archives for a while only or for good. They are about 3 MB each and let an
  old app version's binary be found again without a rebuild.
