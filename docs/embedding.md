# 自分のプログラムに組み込む

PicoRuby (mrubyのVM) を組み込んだCのプログラムで、スケッチを動かします。画面に描く所は、自分で書きます。

動く手本は[p5svg.c](../tools/p5svg/p5svg.c)、受け取るデータの形は[sketch.h](../include/sketch.h)にあります。

1. `build_config`に`conf.gem "/path/to/picoruby-p5mrb"`を足します。`conf.cc.defines`と`conf.gem`の行は、[build_config.rb](../build_config.rb)からも写します。
2. 自分のmrbgemから使う時は、その`mrbgem.rake`に`spec.add_dependency "picoruby-p5mrb"`を書きます。
3. `LCD`クラスに、引数が3つのクラスメソッド`put`を作ります。中では`mrb_fiber_yield`を呼びます。
4. スケッチをfiberで走らせます。`setup`の後と1コマごとに`put`が呼ばれ、自分のプログラムへ戻ります。
5. 戻るたびに`sketch_shapes`、`sketch_chars`の順に呼び、受け取った図形と文字を前の絵の上に描きます。どちらも0個なら、何も描きません。
6. マウスを使うなら、`sketch_mouse(mrb, x, y, 押しているか)`を毎コマ呼びます。

`circle`や`map`などは、どこからでも呼べるメソッドになります。同じ名前のメソッドや、定数`LIST`がすでにあるプログラムには組み込めません。同時に動かせるスケッチは1つです。
