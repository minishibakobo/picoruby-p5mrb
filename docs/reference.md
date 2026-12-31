# 使える関数

左上が(0, 0)で、右と下へ行くほど増えます。

| | |
|---|---|
| 画面 | `createCanvas(幅, 高さ)` `background(色)` `width` `height` |
| 図形 | `circle(x, y, 直径)` `ellipse(x, y, 幅, 高さ)` `rect(x, y, 幅, 高さ)` `square(x, y, 辺)` `triangle(x1, y1, x2, y2, x3, y3)` `line(x1, y1, x2, y2)` `point(x, y)` |
| 色と線 | `fill(色)` `noFill` `stroke(色)` `noStroke` `strokeWeight(太さ)` |
| 文字 | `text(文字列, x, y)` `textSize(大きさ)` |
| 座標 | `push` `pop` `translate(x, y)` `rotate(ラジアン)` `scale(倍率)` |
| 計算 | `random` `random(上)` `random(下, 上)` `map(値, 元の下, 元の上, 先の下, 先の上)` `constrain(値, 下, 上)` `dist(x1, y1, x2, y2)` `lerp(a, b, 割合)` `sin` `cos` `near?(x1, y1, x2, y2, 距離)` `PI` `TWO_PI` `HALF_PI` |
| 動きとマウス | `frameCount` `noLoop` `mouseX` `mouseY` `mouseIsPressed` |

色は0〜255の数で書きます。

```ruby
fill(128)                # 灰色
fill(128, 100)           # 灰色と透明度
fill(255, 200, 90)       # 赤、緑、青
fill(255, 200, 90, 100)  # 赤、緑、青と透明度
```

`near?`は、2点が渡した距離より近いと`true`になります。

## p5.jsに慣れている人へ

- 色の名前や`"#ff0000"`は使えません。数で書きます。
- `arc`、`beginShape`、`noise`、`colorMode`、画像、音、`mousePressed`などのイベントはありません。
- `scale(x, y)`のような、上の表に無い引数の渡し方はできません。
- 文字は回転も拡大もしません。大きさは`textSize`で変えます。
