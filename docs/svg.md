# 手元で絵にする

`p5svg`コマンドは、スケッチの1コマをSVGファイルにします。git、Cコンパイラ、Ruby 3.4以上とrakeを用意してください。Linuxで動きます。

```sh
git clone https://github.com/minishibakobo/picoruby-p5mrb
git clone --depth 1 https://github.com/picoruby/picoruby
cd picoruby
git submodule update --init --recursive --depth 1 mrbgems/picoruby-mruby/lib/mruby mrbgems/mruby-compiler mrbgems/mruby-bin-mrbc
MRUBY_CONFIG=../picoruby-p5mrb/build_config.rb rake
```

花の60コマ目を絵にします。

```sh
bin/p5svg ../picoruby-p5mrb/examples/flower.rb 60 > flower.svg
```

`flower.svg`をブラウザで開いてください。自分のスケッチも、ファイル名を替えれば同じように絵になります。
