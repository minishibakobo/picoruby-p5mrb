# 粒。落ちて、下まで来たら、また吹き出す
class Dot
  attr_reader :x, :y, :hue

  def self.many(n) = Array.new(n) { |i| Dot.new(random(300, 420), random(-200, 400), random(-2.2, 2.2), random(-9, 0), i * 200 / n) }

  def initialize(x, y, vx, vy, hue)
    @x = x
    @y = y
    @vx = vx
    @vy = vy
    @hue = hue
  end

  # g は重力
  def fall(g)
    @vy += g
    @x += @vx
    @y += @vy
    return if @y < 410.0
    @x = 360.0
    @y = 400.0
    @vy = -4.0 - @hue * 0.03
    @vx *= 0.9
  end

  # (mx, my) の近くなら離れる
  def avoid(mx, my)
    dx = @x - mx
    dy = @y - my
    return if dx * dx + dy * dy > 6400.0
    @vx += dx * 0.02
    @vy += dy * 0.02
  end
end

def setup
  createCanvas(720, 400)
  @dots = Dot.many(5000)
end

def draw
  background(28, 10, 22)
  noStroke()
  mx = mouseX
  my = mouseY
  @dots.each { |d| d.fall(0.12) }
  @dots.each { |d| d.avoid(mx, my) }
  @dots.each do |d|
    fill(255, d.hue, 90)
    circle(d.x, d.y, 5)
  end
end

P5.init
