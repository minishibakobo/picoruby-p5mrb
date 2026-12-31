# p5svg を作る、いちばん小さい設定。PicoRuby の checkout で: MRUBY_CONFIG=<この file> rake
MRuby::Build.new do |conf|
  conf.toolchain :gcc
  conf.ports :posix
  conf.cc.defines << "PICORB_PLATFORM_POSIX" << "MRB_TICK_UNIT=4" << "MRB_TIMESLICE_TICK_COUNT=3" << "MRB_INT64" << "MRB_NO_BOXING" << "MRB_UTF8_STRING" << "MRB_ARY_LENGTH_MAX=0"
  conf.picoruby(alloc_estalloc: false)
  conf.gem core: "mruby-compiler"
  conf.gem core: "picoruby-mruby"
  %w[mruby-string-ext mruby-array-ext mruby-enum-ext mruby-numeric-ext mruby-range-ext mruby-kernel-ext].each { |g| conf.gem core: "picoruby-mruby/lib/mruby/mrbgems/#{g}" }
  conf.gem __dir__
end
