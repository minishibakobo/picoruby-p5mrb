// スケッチを走らせて、1 コマを SVG にする: p5svg <スケッチ.rb> [コマの番号] > out.svg
// 自分の program に載せる時の手本でもある: LCD.put を用意し、1 コマごとに止め、sketch_shapes と sketch_chars で受け取る
#include <math.h>
#include <mruby.h>
#include <mruby/class.h>
#include <mruby/dump.h>
#include <mruby/error.h>
#include <mruby/proc.h>
#include <mruby/string.h>
#include <stdio.h>
#include <stdlib.h>
#include "mrc_compile.h"
#include "mrc_diagnostic.h"
#include "mrc_dump.h"
#include "sketch.h"

// 1 コマの終わり。スケッチは 1 つの fiber で走らせておき、ここで呼んだ側へ戻る
static mrb_value put(mrb_state *mrb, mrb_value self) { return mrb_fiber_yield(mrb, 0, NULL); }
static mrb_value resume(mrb_state *mrb, void *fiber) { return mrb_fiber_resume(mrb, *(mrb_value *)fiber, 0, NULL); }

static char *slurp(const char *path, size_t *n) {
  FILE *f = fopen(path, "rb");
  if (!f) return NULL;
  size_t room = 65536;
  char *s = malloc(room);
  for (*n = 0;; room *= 2, s = realloc(s, room)) {
    *n += fread(s + *n, 1, room - 1 - *n, f);
    if (*n < room - 1) break;
  }
  fclose(f);
  s[*n] = 0;
  return s;
}

static uint8_t *compile(mrb_state *mrb, const char *path, const char *text, size_t n, size_t *size) {
  mrc_ccontext *c = mrc_ccontext_new(mrb);
  mrc_ccontext_filename(c, path);
  const uint8_t *s = (const uint8_t *)text;
  mrc_irep *irep = mrc_load_string_cxt(c, &s, n);
  for (mrc_diagnostic_list *d = c->diagnostic_list; d; d = d->next)
    if (d->code == MRC_PARSER_ERROR || d->code == MRC_GENERATOR_ERROR) {
      fprintf(stderr, "%s:%d: %s\n", path, (int)d->line, d->message);
      return NULL;
    }
  uint8_t *code = NULL;
  return irep && mrc_dump_irep(c, irep, MRC_DUMP_DEBUG_INFO, &code, size) == MRC_DUMP_OK ? code : NULL;
}

static void paint(uint32_t c) { printf(" fill=\"#%02x%02x%02x\" fill-opacity=\"%.3g\"", c & 255, c >> 8 & 255, c >> 16 & 255, (c >> 24) / 255.0); }
// 半径 (r, s) の丸か、半分の幅と高さが (r, s) の四角
static void ring(int box, double r, double s) {
  if (box) printf("M%g %gH%gV%gH%gZ", -r, -s, r, s, -r);
  else printf("M%g 0A%g %g 0 1 0 %g 0A%g %g 0 1 0 %g 0Z", -r, r, s, r, r, s, -r);
}

// 画面に残っている図形。背景を塗らないコマは重ね描きになるので、画面の全部を不透明に塗る四角が来るまで溜めておく
static sketch_shape *kept;
static size_t n, room;
static uint32_t size; // 幅 << 16 | 高さ
static sketch_char letters[2000]; // 文字は、いまのコマの分だけ
static uint32_t nletters;

// 1 コマ分を受け取る。setup の後も含めて、LCD.put のたびに呼ぶ
static void take(mrb_state *mrb) {
  const sketch_shape *q;
  const uint32_t more = sketch_shapes(mrb, &q, &size);
  const sketch_char *t;
  const uint32_t m = sketch_chars(&t);
  if (!more && !m) return; // 何も描かないコマ。前の絵のまま
  for (nletters = 0; nletters < m && nletters < 2000; nletters++) letters[nletters] = t[nletters];
  const float w = (size >> 16) / 2.0f, h = (size & 65535) / 2.0f;
  if (n + more > room) kept = realloc(kept, (room = (n + more) * 2) * sizeof *kept);
  for (uint32_t i = 0; i < more; i++) {
    const sketch_shape *s = q + i;
    if (s->kind == 0 && s->cx == w && s->cy == h && s->ux == w && s->vy == h && s->uy == 0 && s->vx == 0 && s->color >> 24 == 255) n = 0;
    kept[n++] = *s;
  }
}

static void svg(void) {
  const sketch_shape *q = kept;
  const sketch_char *t = letters;
  const uint32_t m = nletters;
  printf("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %u %u\" width=\"%u\" height=\"%u\">\n", size >> 16, size & 65535, size >> 16, size & 65535);
  for (size_t i = 0; i < n; i++, q++) {
    const double w = hypot(q->ux, q->uy), h = hypot(q->vx, q->vy);
    if (w < 1e-6 || h < 1e-6) continue;
    printf("<path transform=\"matrix(%g %g %g %g %g %g)\" fill-rule=\"evenodd\"", q->ux / w, q->uy / w, q->vx / h, q->vy / h, q->cx, q->cy);
    paint(q->color);
    printf(" d=\"");
    if (q->kind == 4) printf("M%g %gH%gL%g %gZ", -w, -h, w, -w, h);
    else {
      const int box = q->kind == 0 || q->kind == 3;
      ring(box, w, h);
      if (q->kind >= 2 && w > q->par && h > q->par) ring(box, w - q->par, h - q->par); // 線だけの図形は、中を抜く
    }
    printf("\"/>\n");
  }
  for (uint32_t i = 0; i < m;) { // 続きの文字は 1 本の文字列にする。1 字ずつ置くと、字の幅の見積もりがずれて重なる
    const sketch_char *a = t + i;
    printf("<text x=\"%g\" y=\"%g\" font-size=\"%g\" font-family=\"sans-serif\" xml:space=\"preserve\"", a->x, a->y, a->size);
    paint(a->color);
    printf(">");
    double x = a->x;
    do {
      printf("&#%u;", t[i].code);
      x += a->size * (t[i].code > 255 ? 1 : 0.56);
    } while (++i < m && fabs(t[i].x - x) < 0.5 + (t + i - a) * 0.13 && t[i].y == a->y && t[i].size == a->size && t[i].color == a->color);
    printf("</text>\n");
  }
  printf("</svg>\n");
}

int main(int argc, char **argv) {
  const long frame = argc > 2 ? atol(argv[2]) : 1;
  if (argc < 2 || argc > 3 || argv[1][0] == '-' || frame < 1) return fprintf(stderr, "usage: p5svg <sketch.rb> [frame, from 1] > out.svg\n"), 2;
  size_t bytes, code_size;
  char *text = slurp(argv[1], &bytes);
  if (!text) return perror(argv[1]), 1;
  mrb_state *mrb = mrb_open();
  if (!mrb || mrb->exc) return fprintf(stderr, "p5svg: the VM did not start\n"), 1;
  uint8_t *code = compile(mrb, argv[1], text, bytes, &code_size);
  if (!code) return 1;
  mrb_define_class_method(mrb, mrb_define_class(mrb, "LCD", mrb->object_class), "put", put, MRB_ARGS_REQ(3));
  struct RProc *proc = mrb_proc_new(mrb, mrb_read_irep_buf(mrb, code, code_size));
  MRB_PROC_SET_TARGET_CLASS(proc, mrb->object_class);
  mrb_value fiber = mrb_fiber_new(mrb, proc);
  mrb_gc_register(mrb, fiber);
  sketch_mouse(mrb, -999, -999, 0); // マウスは画面の外
  for (long i = 0; i <= frame; i++) { // 1 回目は setup まで
    const int ai = mrb_gc_arena_save(mrb);
    mrb_bool failed = FALSE;
    mrb_value e = mrb_protect_error(mrb, resume, &fiber, &failed);
    if (failed) {
      mrb->exc = mrb_obj_ptr(e);
      mrb_print_error(mrb); // 行の番号つき
      return 1;
    }
    if (!mrb_test(mrb_fiber_alive_p(mrb, fiber))) return fprintf(stderr, "%s: the sketch ended. Put P5.init on the last line\n", argv[1]), 1;
    mrb_gc_arena_restore(mrb, ai);
    take(mrb);
  }
  svg();
  return 0;
}
