MRuby::Gem::Specification.new("picoruby-p5mrb") do |spec|
  spec.license = "MIT"
  spec.author = "bash0C7"
  spec.summary = "Draw with p5-style functions: setup, draw, circle"
  spec.add_dependency "mruby-math", gemdir: "#{MRUBY_ROOT}/mrbgems/picoruby-mruby/lib/mruby/mrbgems/mruby-math"
  next if build.is_a?(MRuby::CrossBuild)

  # p5svg は、手元の機械の build でだけ作る
  spec.add_dependency "mruby-compiler"
  spec.add_dependency "mruby-fiber", gemdir: "#{MRUBY_ROOT}/mrbgems/picoruby-mruby/lib/mruby/mrbgems/mruby-fiber"
  spec.bins = %w[p5svg]
end
