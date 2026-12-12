# Patches Open PDF Studio needs

Written on 2026-12-10 from a reading of `chromium/8100` and `main` in this clone. Updated on 2026-12-10 when patch 1
was committed, and on 2026-12-12 when it moved to `chromium/8206`, the release the app uses since its epic 036. Line
numbers are for `chromium/8206` before the patch, unless a line says otherwise.

## 1. Write `Tc` and `Tw` for rewritten text objects (needed)

**Status:** on `openpdfstudio/8206` as commit `8d22d401f` (2026-12-12), on top of `chromium/8206` at `9469fd74d`
(2026-12-04); on `openpdfstudio/8100` as `f476d5c3a` (2026-12-10), which is kept. Not offered upstream. Upstream still
lacks it: on 2026-12-11 `ProcessText` writes no `Tc`/`Tw` on `chromium/8206`, `chromium/8215` and `main`. On
`openpdfstudio/8206` the comment above `ProcessDefaultGraphics` is at :908-912, the function at :913-921, and
`ProcessText` writes `Tc` at :1011 and `Tw` at :1015. The app side (turning on
`Character_and_word_spacing_survive_content_rewrites`, the 031 spike) is app epic 035.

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
  `chromium/8100`, `chromium/8206` and `main`.
- **Horizontal scaling (`Tz`).** The parser folds it into the text matrix (`OnChangeTextMatrix`,
  `core/fpdfapi/page/cpdf_streamcontentparser.cpp:1499-1506`), which `Tm` writes. Kept only if the stream where the
  object is written starts with `100 Tz`, which the patch ensures (see "The change").
- **Text rise (`Ts`).** The parser adds it to the text position (`core/fpdfapi/page/cpdf_allstates.cpp:183`), which
  ends up in the matrix too. Kept only if the stream starts with `0 Ts`, which the patch ensures (see "The change").
- **Marked content.** `ProcessContentMarks` writes `BMC`/`BDC`/`EMC` around the objects.

The values are on the object: `pTextObj->text_state().GetCharSpace()` and `GetWordSpace()`
(`core/fpdfapi/page/cpdf_textstate.h:52-56`). `CPDF_TextObject` uses them for its glyph positions
(`core/fpdfapi/page/cpdf_textobject.cpp:174-187`, :298-337), which is why the live page looks right and only the
written stream is wrong.

### The change

`ProcessText` writes the two operators after the `Tr` line (:1000 before the patch), when they are not zero:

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

The second part is in `ProcessDefaultGraphics`, which starts every stream that `GenerateContent()` regenerates or
adds. It now resets the text state with the other defaults, before the default `gs`:

```cpp
  *buf << "0 0 0 RG 0 0 0 rg 1 w "
       << static_cast<int>(CFX_GraphStateData::LineCap::kButt) << " J "
       << static_cast<int>(CFX_GraphStateData::LineJoin::kMiter) << " j "
       << "0 Tc 0 Tw 100 Tz 0 Ts\n";
```

The reason: a page's earlier, untouched content streams are not wrapped in `q` … `Q`, so they can leave `Tc`, `Tw`,
`Tz` or `Ts` set for the next stream. The parser folds `Tz` into the text matrix and `Ts` into the text position, so
the `Tm` that `ProcessText` writes already contains them, and inherited values would be applied a second time.
`ProcessPageObjects` (forms, annotation appearances) is unchanged, because those streams start from their own default
state.

Points checked for the patch:

- **Units.** `Tc` and `Tw` are in unscaled text space units, and PDFium stores the operand as it was read
  (`Handle_SetCharSpace`, `core/fpdfapi/page/cpdf_streamcontentparser.cpp:1229-1230`, also the `"` operator at
  :1570-1571), so writing the stored value back is right. `TextStateRoundTrip` (below) confirms it with a `Tm`
  scaled by 2 and font size 12.
- **Scope.** `ProcessGraphics` wraps each object in `q` … `Q` (:819), and `Tc`/`Tw` are part of the graphics state,
  so a value does not leak into the next object in the stream. Values left by earlier untouched streams are cleared
  by the reset at the start of the stream. Writing `Tc`/`Tw` only when not zero is therefore enough.
- **Text state left for later streams.** Text state that a regenerated stream used to leave for later untouched
  streams is not kept: the stream is wrapped in `q` … `Q`, as for colours and line width. Not fixed.
- **The order** inside `BT` … `ET` does not matter for these operators; after `Tr` keeps the existing output
  unchanged for text without spacing, so existing tests still pass.
- **`Tw` applies only to the single-byte code 32.** PDFium already handles that when it computes positions
  (`GetWordSpaceIfNeeded`, `cpdf_textobject.cpp:30`); the writer needs nothing extra.

### Tests

- **PDFium's unit tests:** in `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`. The existing `ProcessText`
  and `ProcessStandardText` pass unchanged. The four tests below fail without the patch (checked on 8206 by taking
  the generator from `upstream/chromium/8206`).
  - `ProcessTextWithCharAndWordSpace`: the operators and the number format, with one or both values.
  - `ProcessDefaultGraphicsResetsTextState`: the exact output of the stream start.
  - `TextStateRoundTrip`: write and re-parse with `150 Tz`, a scaled `Tm`, `4 Ts`, `3 Tc`, `5 Tw`; same spacing and
    same bounding box. A second object without spacing in the same stream stays without.
  - `NewStreamDoesNotInheritTextState`: an untouched stream leaves `3 Tc 5 Tw 150 Tz 4 Ts`, then a new stream; its
    text has none of the four.
- **Run them** with `bash openpdfstudio/test.sh 'CPDFPageContentGeneratorTest.*'`, and the whole suite with
  `bash openpdfstudio/test.sh` (see `building.md`). The reset makes the regenerated stream 13 bytes larger once
  compressed, so the expected sizes in `SaveWithoutSubsetWithNewText` and `SaveWithSubsetWithNewText`
  (`fpdfsdk/fpdf_save_embeddertest.cpp`) changed in the same commit. On `chromium/8206` they are 5017 and 4467 as
  well (measured in the Docker build).
- **Google's `GenerateContent*` tests** (`8952e43dc`, on `chromium/8206` and later):
  `GenerateContentWrapsStreamWithoutLeadingSave`, `GenerateContentBalancesUnmatchedSaves`,
  `GenerateContentBalancesUnmatchedSavesWithCTM` and `GenerateContentRemovesStreamAndAddsNewObject` compare whole
  regenerated streams, so the reset changes their expected strings (`0 J 0 j` -> `0 J 0 j 0 Tc 0 Tw 100 Tz 0 Ts`),
  and the patch commit updates them. They carry `TODO(crbug.com/578639452)` comments, so Google will likely change
  them again and the next move may conflict there.
- **Embedder test:** if upstream asks for it, an embedder test that loads a page with `3 Tc`, changes an object and
  checks the saved text's width.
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

Also reset Tc, Tw, Tz and Ts at the start of each regenerated stream,
next to the other default graphics state. Earlier content streams can
leave them set, and the written text matrix already includes the
horizontal scaling and the text rise, so inherited values would be
applied on top of it.

The generated stream now resets Tc and Tw with the other text state
("0 Tc 0 Tw 100 Tz 0 Ts"), so saved files grow by 13 bytes. Update the
expected sizes in SaveWithoutSubsetWithNewText (5004 -> 5017) and
SaveWithSubsetWithNewText (4454 -> 4467).

The reset is part of every stream that GenerateContent() regenerates
or appends, so also update the expected streams in the
GenerateContent* tests of CPDFPageContentGeneratorTest.
```

Plus the `Bug:` line if an issue is filed at `https://issues.chromium.org` (component PDFium) before uploading.

## 2. Optional, only if the owner rules for them

Each of these adds an exported function, so the app needs one more `[LibraryImport]` in its bindings
(`OpenPdfStudio.Core/Pdfium/Native/`), which `Every_binding_is_exported` checks, and the patch must be carried
through every update. Not started.

- **A Stamp annotation's `/Name` as a name.** `FPDFAnnot_SetStringValue` (`fpdfsdk/fpdf_annot.cpp:1105`) always
  writes a string, and a string `/Name` is not valid PDF, so the app leaves `/Name` out (app task 031.18). A setter
  that writes a name object, for example `FPDFAnnot_SetNameValue(annot, key, value)` in `public/fpdf_annot.h`.
- **Mark parameters as names.** `FPDFPageObjMark_SetStringParam` (`fpdfsdk/fpdf_editpage.cpp:765`) writes strings,
  and `FPDFPageObjMark_GetParamStringValue` (:664) reads only strings, so Acrobat's header, footer and watermark tags,
  whose parameters are names, cannot be found (app epic 031). A name setter and a getter that also returns names.

## Not needed

- `TJ` kerning needs nothing. `Tz` and `Ts` need no writing of their own, because they are in `Tm`, but the
  stream-start reset of patch 1 is what keeps them right. (The app's roadmap and the 032 brief raised kerning as a
  question on 2026-12-09 from a misread of `main`; the code here settles it.)
