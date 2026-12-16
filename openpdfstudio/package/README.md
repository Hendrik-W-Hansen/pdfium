# OpenPdfStudio.PDFium

Native PDFium binaries for Open PDF Studio: `runtimes/win-x64/native/pdfium.dll`,
`runtimes/linux-x64/native/libpdfium.so` and `runtimes/osx-arm64/native/libpdfium.dylib`. The package has no
managed code; .NET copies the library of the runtime it builds or publishes for.

The binaries are built from https://github.com/Hendrik-W-Hansen/pdfium, branch `openpdfstudio/<build>`: Google's
PDFium release `chromium/<build>` with a small patch that keeps character and word spacing (`Tc`, `Tw`) when
PDFium regenerates a page's content. They are built in that repository's GitHub Actions with the build steps of
[bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) (no V8, no XFA). Its release
`openpdfstudio/<version>` names the exact commit and holds the build archives with headers and import library.

The package is made for Open PDF Studio and is not published on nuget.org.

## Licence

PDFium is licensed under BSD-3-Clause and Apache-2.0, and the third-party code in the binaries under the licences
in the package's `licenses/` folder.
