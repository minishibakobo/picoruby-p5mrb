# 星。ゆっくり動いて、端で跳ね返る
class Star
  attr_reader :x, :y

  def self.many(n) = Array.new(n) { Star.new(random(0, 720), random(0, 400), random(-0.6, 0.6), random(-0.6, 0.6)) }

  def initialize(x, y, vx, vy)
    @x = x
    @y = y
    @vx = vx
    @vy = vy
  end

  def drift(speed)
    @x += @vx * speed
    @y += @vy * speed
    @vx = -@vx if @x < 0.0 || @x > 720.0
    @vy = -@vy if @y < 0.0 || @y > 400.0
  end
end

def setup
  createCanvas(720, 400)
  @stars = Star.many(120)
end

def draw
  background(10, 18, 40)
  @stars.each { |s| s.drift(1.0) }

  stroke(120, 180, 255, 90)
  @stars.each do |a|
    @stars.each do |b|
      line(a.x, a.y, b.x, b.y) if near?(a.x, a.y, b.x, b.y, 40)
    end
  end

  noStroke()
  @stars.each do |s|
    fill(255, 240, 200)
    circle(s.x, s.y, 5)
  end
end

P5.init
