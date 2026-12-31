# 図形の関数は LIST に書き、1 コマの終わりに LCD.put(0, 0, 1) を呼ぶ。LCD は、組み込む側が用意する
unless Object.const_defined?(:LIST)
  LIST = [0, 0, 0, 0]
  15.times { LIST.concat(LIST) }
end
LIST[0] = 4
PI = 3.141592653589793
TWO_PI = PI * 2
HALF_PI = PI / 2
def circle(x, y, d)
  n = LIST[0]
  LIST[n] = (((x * 8).to_i & 65535) << 32) | (((y * 8).to_i & 65535) << 16) | ((d * 8).to_i & 65535)
  LIST[n + 1] = 4294967296 | ((d * 8).to_i & 65535)
  LIST[0] = n + 2
end
def ellipse(x, y, w, h)
  n = LIST[0]
  LIST[n] = (((x * 8).to_i & 65535) << 32) | (((y * 8).to_i & 65535) << 16) | ((w * 8).to_i & 65535)
  LIST[n + 1] = 4294967296 | ((h * 8).to_i & 65535)
  LIST[0] = n + 2
end
def rect(x, y, w, h)
  n = LIST[0]
  LIST[n] = (((x * 8).to_i & 65535) << 32) | (((y * 8).to_i & 65535) << 16) | ((w * 8).to_i & 65535)
  LIST[n + 1] = 8589934592 | ((h * 8).to_i & 65535)
  LIST[0] = n + 2
end
def line(x, y, a, b)
  n = LIST[0]
  LIST[n] = (((x * 8).to_i & 65535) << 32) | (((y * 8).to_i & 65535) << 16) | ((a * 8).to_i & 65535)
  LIST[n + 1] = 12884901888 | ((b * 8).to_i & 65535)
  LIST[0] = n + 2
end
# 色は p5 と同じ: 1 つは灰色、2 つは灰色と透明度、3 つは赤緑青、4 つは透明度も
def fill(r, g = -65536, b = -65536, a = 255)
  if b == -65536
    a = g if g != -65536
    g = r
    b = r
  end
  __op(4, 0, ((r.to_i & 255) << 24) | ((g.to_i & 255) << 16) | ((b.to_i & 255) << 8) | (a.to_i & 255))
end
def square(x, y, s) = rect(x, y, s, s)
# 点は、線の色と太さの丸
def point(x, y) = __op(17, (((x * 8).to_i & 65535) << 16) | ((y * 8).to_i & 65535), 0)
def triangle(x, y, a, b, c, d)
  __op(15, (((x * 8).to_i & 65535) << 32) | (((y * 8).to_i & 65535) << 16) | ((a * 8).to_i & 65535), (b * 8).to_i & 65535)
  __op(16, 0, (((c * 8).to_i & 65535) << 16) | ((d * 8).to_i & 65535))
end
# 値の計算
def map(v, a, b, c, d) = c + (d - c) * (v - a).to_f / (b - a)
def constrain(v, low, high) = v < low ? low : v > high ? high : v
def dist(x, y, a, b) = Math.sqrt((a - x) * (a - x) + (b - y) * (b - y))
def lerp(a, b, t) = a + (b - a) * t
def __op(op, a, b)
  n = LIST[0]
  LIST[n] = a
  LIST[n + 1] = (op << 32) | b
  LIST[0] = n + 2
end
def stroke(r, g = -65536, b = -65536, a = 255)
  if b == -65536
    a = g if g != -65536
    g = r
    b = r
  end
  __op(5, 0, ((r.to_i & 255) << 24) | ((g.to_i & 255) << 16) | ((b.to_i & 255) << 8) | (a.to_i & 255))
end
def background(r, g = -65536, b = -65536, a = 255)
  if b == -65536
    a = g if g != -65536
    g = r
    b = r
  end
  __op(6, 0, ((r.to_i & 255) << 24) | ((g.to_i & 255) << 16) | ((b.to_i & 255) << 8) | (a.to_i & 255))
end
def noFill = __op(4, 0, 0)
def noStroke = __op(5, 0, 0)
def strokeWeight(w) = __op(7, (w * 8).to_i, 0)
def push = __op(8, 0, 0)
def pop = __op(9, 0, 0)
def translate(x, y) = __op(10, (((x * 8).to_i & 65535) << 16) | ((y * 8).to_i & 65535), 0)
def rotate(a) = __op(11, (a * 166886.053605).to_i & 1048575, 0)
def scale(s) = __op(12, (s * 1000).to_i & 4294967295, 0)
$p5_width = 720
$p5_height = 400
def createCanvas(w, h)
  w = w.to_i
  h = h.to_i
  $p5_width = w
  $p5_height = h
  __op(13, (w << 16) | h, 0)
end
def near?(x, y, a, b, r) = (x - a) * (x - a) + (y - b) * (y - b) < r * r
def textSize(n)
  $p5_text = n
end
$p5_text = 16
def text(s, x, y)
  s = s.to_s
  i = 0
  n = s.size
  while i < n
    c = s[i].ord
    __op(14, (((x * 8).to_i & 65535) << 32) | (((y * 8).to_i & 65535) << 16) | (($p5_text * 8).to_i & 65535), c)
    x += c > 255 ? $p5_text : $p5_text * 0.56
    i += 1
  end
end
def width = $p5_width
def height = $p5_height
def mouseX = LIST[1]
def mouseY = LIST[2]
def mouseIsPressed = LIST[3] == 1
def frameCount = $p5_frame
def sin(a) = Math.sin(a)
def cos(a) = Math.cos(a)
# random は 0 以上 1 未満、random(b) は b 未満、random(a, b) は a 以上 b 未満
def random(a = nil, b = nil)
  if b.nil?
    b = a || 1
    a = 0
  end
  $p5_seed = ($p5_seed * 1103515245 + 12345) & 2147483647
  a + (b - a) * (($p5_seed >> 8) % 65536) / 65536.0
end
$p5_seed = 7
$p5_frame = 0
def __fail(e)
  m = "#{e.class}: #{e.message}"
  LIST[0] = 4
  LIST[130000] = m.bytesize
  i = 0
  while i < m.bytesize && i < 300
    LIST[130001 + i] = m.getbyte(i)
    i += 1
  end
  while true
    LCD.put(0, 0, 1)
  end
end
$p5_running = false
$p5_loop = true
def noLoop
  $p5_loop = false
end
alias __loop loop
# ブロックがあれば、いつもの loop
def loop(&block)
  return __loop(&block) if block
  $p5_loop = true
end
def __flip
  raise "too many shapes: up to about 64,000 commands per frame" if LIST[0] > 129000
  LCD.put(0, 0, 1)
end
module P5
  def self.init(*)
    $p5_running = true
    setup
    __flip
    while true
      unless $p5_loop || $p5_frame == 0 # 止まっている間は、空の列を渡す (絵は前のまま)。1 コマ目だけは必ず描く
        LIST[0] = 4
        LCD.put(0, 0, 1)
        next
      end
      LIST[0] = 4
      $p5_frame += 1
      draw
      __flip
    end
  end
end
