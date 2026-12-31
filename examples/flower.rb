# 花びら。中心からの角度と遠さを持つ
class Petal
  attr_reader :angle, :far, :size, :red, :blue

  def self.many(n) = Array.new(n) { |i| Petal.new(i, n) }

  def initialize(i, n)
    @angle = i * 2.39996
    @far = i * 180.0 / n
    @size = 6.0 + i * 16.0 / n
    @red = 230 - i * 150 / n
    @blue = 60 + i * 150 / n
  end

  def turn(a)
    @angle += a
  end
end

def setup
  createCanvas(720, 400)
  @petals = Petal.many(600)
end

def draw
  background(255, 246, 236)
  noStroke()
  @petals.each { |p| p.turn(0.004) }
  @petals.each do |p|
    push
    translate(360, 200)
    rotate(p.angle)
    translate(p.far, 0)
    fill(p.red, 60, p.blue)
    ellipse(0, 0, p.size, 6)
    pop
  end
end

P5.init
