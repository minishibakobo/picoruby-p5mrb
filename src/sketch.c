#include <mruby.h>
#include <mruby/array.h>
#include <mruby/variable.h>
#include "../include/sketch.h"
#include "../include/sketch_render.h"
static struct RArray *list;
static uint64_t word(uint32_t i) { return (uint64_t)mrb_integer(ARY_PTR(list)[i]); }
// 列は定数 LIST。mrb_state ごとに違うので、毎回引く
static void find(mrb_state *mrb) { list = mrb_ary_ptr(mrb_const_get(mrb, mrb_obj_value(mrb->object_class), mrb_intern_lit(mrb, "LIST"))); }
uint32_t sketch_shapes(mrb_state *mrb, const sketch_shape **out, uint32_t *size) {
  find(mrb);
  const uint32_t n = render(word, size);
  *out = insts;
  return n;
}
uint32_t sketch_chars(const sketch_char **out) { *out = chrs; return nchrs; }
void sketch_mouse(mrb_state *mrb, int x, int y, int down) {
  const int v[3] = {x, y, down};
  find(mrb);
  for (int i = 0; i < 3; i++) ARY_PTR(list)[i + 1] = mrb_fixnum_value(v[i]);
}
uint64_t sketch_word(mrb_state *mrb, uint32_t i) { find(mrb); return word(i); }
void mrb_picoruby_p5mrb_gem_init(mrb_state *mrb) {}
void mrb_picoruby_p5mrb_gem_final(mrb_state *mrb) {}
