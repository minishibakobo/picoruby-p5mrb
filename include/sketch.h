// スケッチが描いた図形と文字を受け取る。1 コマの後に呼ぶ
#ifndef SKETCH_H
#define SKETCH_H
#include <mruby.h>
#include <stdint.h>
// 四角 1 つ (36 バイト)。中心 (cx, cy)、横の半分 (ux, uy)、縦の半分 (vx, vy)。kind: 0 四角、1 丸、2 丸の輪、3 四角の枠、4 三角 (par は線の太さ)。color は RGBA の順のバイト
typedef struct { float cx, cy, ux, uy, vx, vy, kind, par; uint32_t color; } sketch_shape;
// 文字 1 つ。位置、大きさ、色、Unicode の番号
typedef struct { float x, y, size; uint32_t color, code; } sketch_char;
// 数を返し、*out に並びを入れる。size は画面の大きさ (幅 << 16 | 高さ)。並びは次に呼ぶまで有効。
// 図形も文字も 0 個の時は、何も描かないコマなので、前の絵をそのまま残す
// 色、太さ、画面の大きさは次のコマへ続くので、setup の後も含めて、LCD.put のたびに必ず呼ぶ。状態は 1 つだけなので、同時に動かせるスケッチは 1 つ
uint32_t sketch_shapes(mrb_state *mrb, const sketch_shape **out, uint32_t *size);
// 文字の並び。sketch_shapes の後に呼ぶ
uint32_t sketch_chars(const sketch_char **out);
// マウスの位置と、押しているか
void sketch_mouse(mrb_state *mrb, int x, int y, int down);
// LIST の i 番目 (検査用)
uint64_t sketch_word(mrb_state *mrb, uint32_t i);
#endif
