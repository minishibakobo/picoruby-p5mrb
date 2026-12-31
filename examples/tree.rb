# 枝分かれする木。再帰と push / pop
def setup
  createCanvas(720, 400)
end

def branch(len, deep)
  line(0, 0, 0, -len)
  return if deep == 0
  translate(0, -len)
  push
  rotate(0.4 + sin(frameCount * 0.02) * 0.1)
  branch(len * 0.72, deep - 1)
  pop
  push
  rotate(-0.5)
  branch(len * 0.7, deep - 1)
  pop
end

def draw
  background(240, 244, 236)
  stroke(70, 50, 40)
  translate(360, 390)
  branch(100, 9)
end

P5.init
