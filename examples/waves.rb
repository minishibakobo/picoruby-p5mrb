# 書き替えて遊ぶ用。数や色や図形を変えてみる
def setup
  createCanvas(720, 400)
end

def draw
  background(24, 32, 58)
  noStroke()
  12.times do |row|
    24.times do |col|
      x = 20 + col * 30
      y = 20 + row * 33
      far = dist(x, y, 360, 200)
      big = 14 + sin(far * 0.03 - frameCount * 0.06) * 11
      fill(255, map(far, 0, 410, 230, 80), 120, 220)
      circle(x, y, big)
    end
  end
  fill(255, 90)
  triangle(mouseX, mouseY - 24, mouseX - 22, mouseY + 14, mouseX + 22, mouseY + 14)
end

P5.init
