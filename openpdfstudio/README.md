# The Open PDF Studio fork of PDFium

Written on 2026-12-10. Updated on 2026-12-12 for the move to `chromium/8206`. Updated on 2026-12-16 for the build in
GitHub Actions (fork epic E2).

## Why the fork exists

Open PDF Studio is a free PDF editor for Windows (later macOS and Linux) built on PDFium through its own C#
bindings (`[LibraryImport]`, since app epic 036). Its rule is "PDFium only": the app never writes PDF objects or
content streams by hand (epic 014, decision 5). Some things PDFium does not do the way the app needs, and the
cheapest fix is a small patch to PDFium itself:

- **Character and word spacing are lost.** When PDFium rewrites a page's content stream (after a page object is
  edited, moved or deleted), every text object in that stream loses its `Tc` and `Tw`, so the text shifts. This is the
  reason for the fork. Details and the patch: `patches.md`.
- Optional, only if the owner asks: writing a Stamp annotation's `/Name` as a name, and mark parameters as names
  (also in `patches.md`).

The app accepts the spacing loss until the patched build ships (epic 032, D1), and epic 035 replaces the stock
binary with ours.

## Remotes

| Remote | URL | Use |
|---|---|---|
| `upstream` | `https://pdfium.googlesource.com/pdfium` | Google's PDFium: fetch only |
| `origin` | `https://github.com/Hendrik-W-Hansen/pdfium.git` | the fork: our branches only |

The GitHub repository is public: PDFium is open source (BSD-3-Clause and Apache-2.0, see `LICENSE`), and a public
repository can be checked out by the build without a token.

## Branches

- `openpdfstudio/<build>`: our patches on top of `upstream/chromium/<build>`, one branch per PDFium release we build.
  Today: `openpdfstudio/8206` on `chromium/8206`, the release the app uses (`bblanchon.PDFium.Win32`, `.Linux` and
  `.macOS` 161.0.8206, referenced directly since app epic 036; our package `OpenPdfStudio.PDFium` 161.0.8206.1,
  built from it by fork epic E2, replaces them in app epic 035).
  `openpdfstudio/8100` on `chromium/8100` is the branch before the move; it is kept on `origin` unchanged.
- The GitHub default branch is the branch being built, today `openpdfstudio/8206`: `workflow_dispatch` only offers
  workflows that are on the default branch (see `building.md`).
- Old `openpdfstudio/*` branches are kept, and every binary the app shipped is kept in its release
  `openpdfstudio/<version>` (see `building.md`, "Release and package").
- `main` and `chromium/*` are Google's and only exist as `upstream/...` remote branches (a local `main` may track
  `upstream/main` for reading; it is never pushed).

## Build and releases

The binaries are built, checked, packed and released by this repository's GitHub Actions (`.github/workflows/`, with
pdfium-binaries' scripts in `openpdfstudio/build/`). The releases are named `openpdfstudio/<version>` and are kept for
good. Details are in `building.md`.

## The commits on an `openpdfstudio/*` branch

On top of the release there are two kinds of commit, in any order:

- Fork files: `CLAUDE.md`, this folder and `.github/` (the build workflows, see `building.md`). One or more
  commits, each touching only fork files, never offered upstream.
- Patches: one commit per patch, written as an upstream change (see `patches.md`) and touching only PDFium's own
  files, so it can be cherry-picked or uploaded on its own.

`git log --oneline upstream/chromium/<build>..openpdfstudio/<build>` lists exactly what the fork adds.

## Licence

PDFium's licence applies to the whole tree, including the patches. The app's `THIRD-PARTY-NOTICES.md` names the
binary as a modified PDFium built from this fork.
