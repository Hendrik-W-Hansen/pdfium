# Instructions for agents: the Open PDF Studio fork of PDFium

This repository is a fork of PDFium (`https://pdfium.googlesource.com/pdfium`) kept on GitHub
(`https://github.com/Hendrik-W-Hansen/pdfium`) for one user: the Open PDF Studio app
(`https://github.com/Hendrik-W-Hansen/open-pdf-studio`, locally `C:\Projects\open-pdf-studio`). It carries a few
small patches on top of a PDFium release branch, its own notes and the files that build it, and nothing else.
Everything outside the files named below is Google's code.

Read before doing anything:

- `openpdfstudio/README.md`: why the fork exists, the remotes and the branches.
- `openpdfstudio/patches.md`: the changes Open PDF Studio needs, what PDFium does today, and how each patch is tested.
- `openpdfstudio/updating.md`: how to move the patches to a new PDFium release and take in fixes.
- `openpdfstudio/building.md`: how the binary is built, packaged and used by the app.

In the app repository, the plan was in `tasks/roadmap.md` ("Patched PDFium", epic 035, done) and the reason in
`tasks/032-move-and-resize.md` (D1, D5).

## Rules

- **Never push to `upstream`.** It is Google's repository; patches are offered there only through Gerrit
  (`git cl upload`), and only when the owner asks.
- **Work only on `openpdfstudio/<build>` branches**, each based on `upstream/chromium/<build>`. Do not commit to
  `main` or to any `chromium/*` branch, and do not push them to `origin`.
- **One commit per patch, written as an upstream PDFium change.** It touches only PDFium's own files, says nothing
  about Open PDF Studio in code or comments, follows PDFium's style (`.clang-format`, Chromium C++ style) and has a
  unit test in PDFium's own test files. Its message is in PDFium's form: a one-line summary, a blank line, and the
  why. Then it can be offered upstream as it is.
- **Fork files are separate commits.** `CLAUDE.md`, the `openpdfstudio/` folder and `.github/` (the build workflows;
  the scripts they run are in `openpdfstudio/build/`) are committed apart from the patches, so a patch can be
  cherry-picked or uploaded on its own.
- **Keep the patches small.** Every patch must be carried to each new release. Do not reformat, rename or refactor
  Google's code around a change.
- **No new public functions without the owner's ruling.** The app calls PDFium through its own C# bindings:
  `[LibraryImport]` declarations in `OpenPdfStudio.Core/Pdfium/Native/`, written by hand from PDFium's public
  headers. A new exported function means one more `[LibraryImport]` there, which the app's test
  `Every_binding_is_exported` checks against the loaded binary, and a decision. Patches that only change behaviour
  behind existing functions are preferred.
- **Do not build locally unless asked.** A build needs depot_tools, `gclient sync` and many GB; the normal build is in
  GitHub Actions (see `openpdfstudio/building.md`).
- **Releases are made only by `build-all.yml` with `release` on**, tagged `openpdfstudio/<version>`. A published
  release, its tag and its assets are never deleted or changed; a new build takes the next version
  (`openpdfstudio/building.md`).
- **Commits and pushes only when the owner asks.** End commit messages with the attribution line the session gives.
