# p5.mrb

Rubyで絵を描いて動かす、[PicoRuby](https://github.com/picoruby/picoruby)のmrbgemです。

![600枚の花びら](docs/flower.svg)

**[ブラウザで試す](https://minishibakobo.github.io/picoruby-p5mrb/?v=6bfc7fd2)**

## 最初のスケッチ

[デモページ](https://minishibakobo.github.io/picoruby-p5mrb/?v=6bfc7fd2)に貼って「プレイ」を押すと、黄色い丸が左右に揺れます。

```ruby
def setup
  createCanvas(720, 400)
end

def draw
  background(24, 32, 58)
  noStroke()
  fill(255, 200, 90)
  circle(360 + sin(frameCount * 0.05) * 200, 200, 40)
end

P5.init
```

`setup`は最初に1回、`draw`は1コマごとに呼ばれます。

## もっと使う

- [使える関数](docs/reference.md)
- 例: [花](examples/flower.rb)、[噴水](examples/fountain.rb)、[星](examples/stars.rb)、[波](examples/waves.rb)、[木](examples/tree.rb)
- [手元で絵にする](docs/svg.md)
- [自分のプログラムに組み込む](docs/embedding.md)

[p5.rb](https://github.com/ongaeshi/p5rb)と[p5.js](https://p5js.org/)のDSLを元にしています。

## ライセンス

[MIT](LICENSE)
