// Checks that FPDFPage_GenerateContent() keeps the character spacing (Tc) and
// the word spacing (Tw) of text objects.
//
// The program writes a one-page PDF in memory with two Helvetica text objects,
// "3 Tc (HelloWorld) Tj" and "5 Tw (Hello World) Tj". It loads it, changes the
// fill colour of the first object, regenerates the page content, saves the
// document to memory, loads the saved copy and compares the width of both
// objects before and after.
//
// Exit code: 0 if both widths are kept, 1 if a width changed (the spacing was
// lost), 2 if the check could not run.

#include <fpdf_edit.h>
#include <fpdf_save.h>
#include <fpdfview.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOLERANCE 0.01f

typedef struct {
  char* data;
  size_t size;
  size_t capacity;
} Buffer;

static int append(Buffer* buffer, const void* data, size_t size) {
  if (buffer->size + size > buffer->capacity) {
    size_t capacity = buffer->capacity ? buffer->capacity : 4096;
    char* grown;
    while (capacity < buffer->size + size)
      capacity *= 2;
    grown = (char*)realloc(buffer->data, capacity);
    if (!grown)
      return 0;
    buffer->data = grown;
    buffer->capacity = capacity;
  }
  memcpy(buffer->data + buffer->size, data, size);
  buffer->size += size;
  return 1;
}

static int append_text(Buffer* buffer, const char* text) {
  return append(buffer, text, strlen(text));
}

// An FPDF_FILEWRITE that appends to a Buffer. |base| must be the first member.
typedef struct {
  FPDF_FILEWRITE base;
  Buffer* buffer;
} MemoryWriter;

static int write_block(FPDF_FILEWRITE* self, const void* data,
                       unsigned long size) {
  return append(((MemoryWriter*)self)->buffer, data, size);
}

static const char kContent[] =
    "q BT /F1 12 Tf 3 Tc 72 700 Td (HelloWorld) Tj ET Q\n"
    "q BT /F1 12 Tf 5 Tw 72 650 Td (Hello World) Tj ET Q\n";

// Writes the test PDF, with a correct cross-reference table.
static int write_test_pdf(Buffer* pdf) {
  char line[256];
  long offsets[6];
  long xref;
  int i;

  if (!append_text(pdf, "%PDF-1.7\n"))
    return 0;
  offsets[1] = (long)pdf->size;
  if (!append_text(pdf, "1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n"))
    return 0;
  offsets[2] = (long)pdf->size;
  if (!append_text(pdf,
                   "2 0 obj\n<< /Type /Pages /Kids [3 0 R] /Count 1 >>\nendobj\n"))
    return 0;
  offsets[3] = (long)pdf->size;
  if (!append_text(pdf,
                   "3 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] "
                   "/Resources << /Font << /F1 4 0 R >> >> /Contents 5 0 R >>\n"
                   "endobj\n"))
    return 0;
  offsets[4] = (long)pdf->size;
  if (!append_text(pdf,
                   "4 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica "
                   ">>\nendobj\n"))
    return 0;
  offsets[5] = (long)pdf->size;
  snprintf(line, sizeof(line), "5 0 obj\n<< /Length %d >>\nstream\n",
           (int)strlen(kContent));
  if (!append_text(pdf, line) || !append_text(pdf, kContent) ||
      !append_text(pdf, "\nendstream\nendobj\n"))
    return 0;
  xref = (long)pdf->size;
  if (!append_text(pdf, "xref\n0 6\n0000000000 65535 f \n"))
    return 0;
  for (i = 1; i <= 5; ++i) {
    snprintf(line, sizeof(line), "%010ld 00000 n \n", offsets[i]);
    if (!append_text(pdf, line))
      return 0;
  }
  snprintf(line, sizeof(line),
           "trailer\n<< /Size 6 /Root 1 0 R >>\nstartxref\n%ld\n%%%%EOF\n", xref);
  return append_text(pdf, line);
}

typedef struct {
  float width[2];
  unsigned int red;
  unsigned int green;
  unsigned int blue;
} PageState;

// Reads the widths of the two text objects and the fill colour of the first.
static int read_page(FPDF_PAGE page, PageState* state) {
  unsigned int alpha;
  int count = FPDFPage_CountObjects(page);
  int i;
  if (count != 2) {
    fprintf(stderr, "check_tc_tw: expected 2 page objects, found %d\n", count);
    return 0;
  }
  for (i = 0; i < 2; ++i) {
    FPDF_PAGEOBJECT object = FPDFPage_GetObject(page, i);
    float left, bottom, right, top;
    if (!object || FPDFPageObj_GetType(object) != FPDF_PAGEOBJ_TEXT ||
        !FPDFPageObj_GetBounds(object, &left, &bottom, &right, &top)) {
      fprintf(stderr, "check_tc_tw: object %d is not a text object\n", i);
      return 0;
    }
    state->width[i] = right - left;
  }
  return FPDFPageObj_GetFillColor(FPDFPage_GetObject(page, 0), &state->red,
                                  &state->green, &state->blue, &alpha);
}

// Colours the first object red, regenerates the content and saves to |saved|.
static int modify_and_save(FPDF_DOCUMENT document, FPDF_PAGE page,
                           Buffer* saved) {
  MemoryWriter writer;
  writer.base.version = 1;
  writer.base.WriteBlock = write_block;
  writer.buffer = saved;
  return FPDFPageObj_SetFillColor(FPDFPage_GetObject(page, 0), 255, 0, 0,
                                  255) &&
         FPDFPage_GenerateContent(page) &&
         FPDF_SaveAsCopy(document, &writer.base, FPDF_NO_INCREMENTAL);
}

// Loads |pdf| and reads page 0 into |state|; if |saved| is not NULL, also
// modifies the page and saves the document into |saved|.
static int load(const Buffer* pdf, PageState* state, Buffer* saved) {
  int ok = 0;
  FPDF_PAGE page;
  FPDF_DOCUMENT document = FPDF_LoadMemDocument(pdf->data, (int)pdf->size, NULL);
  if (!document) {
    fprintf(stderr, "check_tc_tw: cannot load the PDF (error %lu)\n",
            (unsigned long)FPDF_GetLastError());
    return 0;
  }
  page = FPDF_LoadPage(document, 0);
  if (page) {
    ok = read_page(page, state) &&
         (!saved || modify_and_save(document, page, saved));
    FPDF_ClosePage(page);
  }
  FPDF_CloseDocument(document);
  return ok;
}

static float distance(float a, float b) {
  return a > b ? a - b : b - a;
}

int main(void) {
  Buffer pdf = {NULL, 0, 0};
  Buffer saved = {NULL, 0, 0};
  PageState before;
  PageState after;
  int result;

  FPDF_InitLibrary();
  if (!write_test_pdf(&pdf) || !load(&pdf, &before, &saved) ||
      !load(&saved, &after, NULL)) {
    printf("check_tc_tw: ERROR, the check could not run\n");
    result = 2;
  } else {
    printf("check_tc_tw: test PDF %d bytes, saved copy %d bytes\n",
           (int)pdf.size, (int)saved.size);
    printf("check_tc_tw: Tc object width before %.2f, after %.2f\n",
           before.width[0], after.width[0]);
    printf("check_tc_tw: Tw object width before %.2f, after %.2f\n",
           before.width[1], after.width[1]);
    printf("check_tc_tw: fill colour after %u %u %u\n", after.red,
           after.green, after.blue);
    if (after.red != 255 || after.green != 0 || after.blue != 0) {
      printf("check_tc_tw: ERROR, the content was not regenerated\n");
      result = 2;
    } else if (distance(before.width[0], after.width[0]) <= TOLERANCE &&
               distance(before.width[1], after.width[1]) <= TOLERANCE) {
      printf("check_tc_tw: PASS, Tc and Tw kept\n");
      result = 0;
    } else {
      printf("check_tc_tw: FAIL, spacing lost\n");
      result = 1;
    }
  }
  fflush(stdout);
  FPDF_DestroyLibrary();
  free(pdf.data);
  free(saved.data);
  return result;
}
