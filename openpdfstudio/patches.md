# Patches Open PDF Studio needs

Written on 2026-12-10 from a reading of `chromium/8100` (the release the app uses) and `main` in this clone. Line
numbers are for `chromium/8100`.

## 1. Write `Tc` and `Tw` for rewritten text objects (needed)

### The problem

When a page object changes, PDFium regenerates the content stream that holds it with `CPDF_PageContentGenerator`.
For each text object, `ProcessText` (`core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp:944-1018`) writes:

```
q <graphics state from ProcessGraphics> BT <matrix> Tm /<font> <size> Tf <mode> Tr [<text> <kerning> <text> …] TJ ET Q
```

It never writes the character spacing (`Tc`) or the word spacing (`Tw`), so after a rewrite they are 0 for every
text object in that stream. Measured in the app (task 011): a colour change on a `3 Tc (HelloWorld) Tj` object
changes its saved width from 111.8 to 75.8 DIPs, and on `5 Tw (Hello World) Tj` from 167.1 to 160.4 DIPs.

What the generator already keeps (checked in the code, so no patch is needed for them):

- **Kerning.** `ProcessText` writes a `TJ` array from `GetCharCodes()` and `GetCharKernings()` (:1002-1016), on
  `chromium/8100` and on `main`.
- **Horizontal scaling (`Tz`).** The parser folds it into the text matrix (`OnChangeTextMatrix`,
  `core/fpdfapi/page/cpdf_streamcontentparser.cpp:1458-1465`), which `Tm` writes.
- **Text rise (`Ts`).** The parser adds it to the text position (`core/fpdfapi/page/cpdf_allstates.cpp:183`), which
  ends up in the matrix too.
- **Marked content.** `ProcessContentMarks` writes `BMC`/`BDC`/`EMC` around the objects.

The values are on the object: `pTextObj->text_state().GetCharSpace()` and `GetWordSpace()`
(`core/fpdfapi/page/cpdf_textstate.h:52-56`). `CPDF_TextObject` uses them for its glyph positions
(`core/fpdfapi/page/cpdf_textobject.cpp:174-187`, :298-337), which is why the live page looks right and only the
written stream is wrong.

### The change

In `ProcessText`, after the `Tr` line (:1000), write the two operators when they are not zero:

```cpp
  const float char_space = pTextObj->text_state().GetCharSpace();
  if (char_space != 0) {
    WriteFloat(*buf, char_space) << " Tc ";
  }
  const float word_space = pTextObj->text_state().GetWordSpace();
  if (word_space != 0) {
    WriteFloat(*buf, word_space) << " Tw ";
  }
```

Points to check while writing it:

- **Units.** `Tc` and `Tw` are in unscaled text space units, and PDFium stores the operand as it was read
  (`Handle_SetCharSpace`, `core/fpdfapi/page/cpdf_streamcontentparser.cpp:1188-1189`, also the `"` operator at
  :1529-1530), so writing the stored value back is right. Confirm with a text object that has a scaled `Tm` and
  a font size other than 1.
- **Scope.** `ProcessGraphics` wraps each object in `q` … `Q` (:819), and `Tc`/`Tw` are part of the graphics state,
  so a value does not leak into the next object. Writing it only when it is not zero is therefore enough.
- **The order** inside `BT` … `ET` does not matter for these operators; after `Tr` keeps the existing output
  unchanged for text without spacing, so existing tests still pass.
- **`Tw` applies only to the single-byte code 32.** PDFium already handles that when it computes positions
  (`GetWordSpaceIfNeeded`, `cpdf_textobject.cpp:30`); the writer needs nothing extra.

### Tests

- **PDFium's unit test:** in `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`, next to `ProcessText`
  (:341), add a test that sets `SetCharSpace` and `SetWordSpace` on a text object and checks that the generated
  stream contains ` Tc ` and ` Tw ` with the values, and one that checks that a text object without spacing gives the
  same output as before. If upstream asks for it, an embedder test that loads a page with `3 Tc`, changes an object
  and checks the saved text's width.
- **In the app:** turn on `Character_and_word_spacing_survive_content_rewrites`
  (`OpenPdfStudio.Core.Tests/TextBlockPdfiumTests.cs`, skipped today), and re-run the `Tc`/`Tw` cases of the 031
  stamp spike (`StampSpike`, "Behind the page").

### Commit message (PDFium style)

```
Write Tc and Tw when generating text object content

CPDF_PageContentGenerator::ProcessText() writes the text matrix, font,
render mode and the TJ array, but not the character and word spacing.
Content regenerated for a page whose text uses Tc or Tw therefore lays
the text out differently. Write both operators when they are non-zero.
```

Plus the `Bug:` line if an issue is filed at `https://issues.chromium.org` (component PDFium) before uploading.

## 2. Optional, only if the owner rules for them

Each of these adds an exported function, so the app needs its own `[DllImport]` (as `PdfiumAnnotNative.cs` does for
other functions) and the patch must be carried through every update. Not started.

- **A Stamp annotation's `/Name` as a name.** `FPDFAnnot_SetStringValue` (`fpdfsdk/fpdf_annot.cpp:1102`) always
  writes a string, and a string `/Name` is not valid PDF, so the app leaves `/Name` out (app task 031.18). A setter
  that writes a name object, for example `FPDFAnnot_SetNameValue(annot, key, value)` in `public/fpdf_annot.h`.
- **Mark parameters as names.** `FPDFPageObjMark_SetStringParam` (`fpdfsdk/fpdf_editpage.cpp:765`) writes strings,
  and `FPDFPageObjMark_GetParamStringValue` (:664) reads only strings, so Acrobat's header, footer and watermark tags,
  whose parameters are names, cannot be found (app epic 031). A name setter and a getter that also returns names.

## Not needed

- `TJ` kerning, `Tz` and `Ts`: kept, see above. (The app's roadmap and the 032 brief raised kerning as a question on
  2026-12-09 from a misread of `main`; the code here settles it.)
